// Sistem de alarma cu senzor de miscare, NodeMCU ESP8266, versiunea 2
// Pinii respecta schema, Rev 1.1 (R3 = 4,7k, D2 = 1N4148 pe buzzer)
//
//   D1 / GPIO5   Iesirea senzorului PIR HC-SR501 (HIGH la miscare)
//   D2 / GPIO4   Buton armare/dezarmare la GND (pull-up intern)
//   D5 / GPIO14  LED prin R2 (220 ohm)
//   D6 / GPIO12  Comanda buzzerului: R1 (1k) -> Q1 BC547
#include <ESP8266WiFi.h>
#include "logica.h"

const uint8_t PIN_PIR = D1, PIN_BUTON = D2, PIN_LED = D5, PIN_BUZZER = D6;

Alarma alarma;

const __FlashStringHelper* mesaj(Stare s) {
  switch (s) {
    case Stare::STABILIZARE: return F("Warming up PIR sensor...");
    case Stare::IESIRE:      return F("System ARMED - exit delay");
    case Stare::ARMAT:       return F("System Ready - Monitoring...");
    case Stare::ALARMA:      return F("ALERT: Motion Detected!");
    case Stare::LIMITATA:    return F("Siren time limit reached");
    case Stare::DEZARMAT:    return F("System DISARMED");
  }
  return F("?");
}

void setup() {
  digitalWrite(PIN_BUZZER, LOW);   // nivelul se pune inainte de a face pinul iesire
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_PIR, INPUT_PULLUP);  // fir intrerupt = HIGH = alarma, deci defectul se observa
  pinMode(PIN_BUTON, INPUT_PULLUP);

  WiFi.mode(WIFI_OFF);             // radioul nu este folosit in aceasta versiune
  WiFi.forceSleepBegin();

  Serial.begin(115200);
  Serial.println();
  alarma.porneste(millis());
  Serial.println(mesaj(alarma.stare()));
}

void loop() {
  static Stare inainte = Stare::STABILIZARE;
  const Iesiri e = alarma.pas(millis(), digitalRead(PIN_PIR) == HIGH,
                              digitalRead(PIN_BUTON) == LOW);
  digitalWrite(PIN_BUZZER, e.buzzer ? HIGH : LOW);
  digitalWrite(PIN_LED, e.led ? HIGH : LOW);

  if (alarma.stare() != inainte) {
    inainte = alarma.stare();
    Serial.println(mesaj(inainte));
  }
  delay(1);                        // lasa timp sistemului intern al placii
}
