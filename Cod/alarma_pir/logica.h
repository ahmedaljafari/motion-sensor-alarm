// Logica alarmei, fara nicio legatura cu placa: se poate testa pe calculator.
#pragma once
#include <stdint.h>

struct Config {
  uint32_t stabilizare_ms = 60000;   // senzorul da impulsuri false dupa pornire
  uint32_t iesire_ms      = 15000;   // timp de plecare dupa rearmarea din buton
  uint32_t mentinere_ms   = 5000;    // alarma dureaza atat dupa ultima miscare
  uint32_t sirena_max_ms  = 180000;  // dupa atat, buzzerul tace, LED-ul ramane
  uint32_t filtru_ms      = 50;      // vibratia contactului
};

enum class Stare : uint8_t { STABILIZARE, IESIRE, ARMAT, ALARMA, LIMITATA, DEZARMAT };

struct Iesiri { bool buzzer; bool led; };

class Alarma {
 public:
  explicit Alarma(const Config& c = Config()) : c_(c) {}

  void porneste(uint32_t acum) {
    stare_ = Stare::STABILIZARE;
    t_stare_ = t_miscare_ = t_buton_ = acum;
    citire_ = stabil_ = false;
    incalzit_ = false;
    t_pornire_ = acum;
  }

  // Se apeleaza la fiecare trecere prin loop().
  Iesiri pas(uint32_t acum, bool miscare, bool buton_apasat) {
    if (!incalzit_ && acum - t_pornire_ >= c_.stabilizare_ms) incalzit_ = true;
    if (apasare(acum, buton_apasat)) comuta(acum);

    switch (stare_) {
      case Stare::STABILIZARE:
        if (incalzit_) trece(Stare::ARMAT, acum);
        break;
      case Stare::IESIRE:
        if (acum - t_stare_ >= c_.iesire_ms) trece(Stare::ARMAT, acum);
        break;
      default:
        break;
    }

    switch (stare_) {
      case Stare::ARMAT:
        if (miscare) { t_miscare_ = acum; trece(Stare::ALARMA, acum); }
        break;
      case Stare::ALARMA:
        if (miscare) t_miscare_ = acum;
        if (acum - t_miscare_ >= c_.mentinere_ms) trece(Stare::ARMAT, acum);
        else if (acum - t_stare_ >= c_.sirena_max_ms) trece(Stare::LIMITATA, acum);
        break;
      case Stare::LIMITATA:              // asteapta liniste, apoi supravegheaza din nou
        if (miscare) t_miscare_ = acum;
        if (acum - t_miscare_ >= c_.mentinere_ms) trece(Stare::ARMAT, acum);
        break;
      default:
        break;
    }
    return {stare_ == Stare::ALARMA, led(acum)};
  }

  Stare stare() const { return stare_; }

 private:
  void trece(Stare s, uint32_t acum) { stare_ = s; t_stare_ = acum; }

  void comuta(uint32_t acum) {
    if (stare_ != Stare::DEZARMAT) trece(Stare::DEZARMAT, acum);
    else trece(incalzit_ ? Stare::IESIRE : Stare::STABILIZARE, acum);
  }

  // Adevarat o singura data la fiecare apasare.
  bool apasare(uint32_t acum, bool apasat) {
    if (apasat != citire_) { citire_ = apasat; t_buton_ = acum; }
    if (citire_ != stabil_ && acum - t_buton_ >= c_.filtru_ms) {
      stabil_ = citire_;
      return stabil_;
    }
    return false;
  }

  // Fiecare stare are semnalul ei luminos.
  bool led(uint32_t acum) const {
    const uint32_t t = acum - t_stare_;
    switch (stare_) {
      case Stare::STABILIZARE: return t % 1000 < 500;                  // clipire lenta
      case Stare::IESIRE:      return t % 250 < 125;                   // clipire rapida
      case Stare::ARMAT:       return t % 3000 < 50;                   // un puls la 3 s
      case Stare::ALARMA:      return true;                            // aprins
      case Stare::LIMITATA:    return t % 1000 < 900;                  // aprins, cu intreruperi
      case Stare::DEZARMAT:    return false;                           // stins
    }
    return false;
  }

  Config c_;
  Stare stare_ = Stare::STABILIZARE;
  uint32_t t_pornire_ = 0, t_stare_ = 0, t_miscare_ = 0, t_buton_ = 0;
  bool citire_ = false, stabil_ = false, incalzit_ = false;
};
