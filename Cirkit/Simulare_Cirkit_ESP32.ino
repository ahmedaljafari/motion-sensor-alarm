// Varianta pentru simularea din Cirkit Designer (ESP32 DevKitC).
// Cirkit nu simuleaza ESP8266; se definesc doar pinii NodeMCU, restul codului e neschimbat.
#define D1 5
#define D2 4
#define D5 14
#define D6 12

// Sistem de alarma cu senzor de miscare - NodeMCU ESP8266
// Pinii respecta schema PIR_Motion_Alarm, Rev 1.0
//
//   D1 / GPIO5   Iesirea senzorului PIR HC-SR501 (HIGH la miscare)
//   D2 / GPIO4   Buton armare/dezarmare la GND (pull-up intern)
//   D5 / GPIO14  LED de alarma prin R2 (220 ohm)
//   D6 / GPIO12  Comanda buzzerului: R1 (1k) -> Q1 BC547

const uint8_t PIR_PIN    = D1;
const uint8_t BUTTON_PIN = D2;
const uint8_t LED_PIN    = D5;
const uint8_t BUZZER_PIN = D6;

const unsigned long WARMUP_MS    = 60000;  // stabilizarea senzorului dupa pornire
const unsigned long HOLD_MS      = 5000;   // alarma mai dureaza atat dupa ultima miscare
const unsigned long DEBOUNCE_MS  = 50;     // filtrarea vibratiei contactului
const unsigned long HEARTBEAT_MS = 3000;   // puls scurt al LED-ului cand e armat
const unsigned long FLASH_MS     = 50;

bool ready  = false;   // stabilizarea s-a incheiat
bool armed  = true;    // sistemul porneste armat
bool alarmOn = false;
unsigned long lastMotion = 0;

// Intoarce true o singura data la fiecare apasare.
bool buttonPressed() {
  static int stableState = HIGH;
  static int lastReading = HIGH;
  static unsigned long lastChange = 0;

  int reading = digitalRead(BUTTON_PIN);
  if (reading != lastReading) {
    lastReading = reading;
    lastChange = millis();
  }
  if (reading != stableState && millis() - lastChange >= DEBOUNCE_MS) {
    stableState = reading;
    return stableState == LOW;   // LOW = apasat
  }
  return false;
}

void setAlarm(bool on) {
  alarmOn = on;
  digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
  digitalWrite(LED_PIN, on ? HIGH : LOW);
}

void setup() {
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.begin(115200);
  Serial.println();
  Serial.println("Warming up PIR sensor...");
}

void loop() {
  unsigned long now = millis();

  if (buttonPressed()) {
    armed = !armed;
    setAlarm(false);
    Serial.println(armed ? "System ARMED" : "System DISARMED");
  }

  if (!ready) {
    if (now < WARMUP_MS) return;   // ignora senzorul cat se stabilizeaza
    ready = true;
    Serial.println(armed ? "System Ready - Monitoring..." : "System Ready - DISARMED");
  }

  if (!armed) return;

  if (digitalRead(PIR_PIN) == HIGH) {
    lastMotion = now;
    if (!alarmOn) {
      setAlarm(true);
      Serial.println("ALERT: Motion Detected!");
    }
  } else if (alarmOn && now - lastMotion >= HOLD_MS) {
    setAlarm(false);
    Serial.println("System Reset - Monitoring...");
  }

  if (!alarmOn) {
    digitalWrite(LED_PIN, now % HEARTBEAT_MS < FLASH_MS ? HIGH : LOW);
  }
}
