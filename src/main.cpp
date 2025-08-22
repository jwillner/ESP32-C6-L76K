#include <Arduino.h>
#include <TinyGPSPlus.h>

// Pins am ESP32-C6 für den GPS-UART (UART1):
// MCU-RX (liest vom L76K-TX)  -> GPIO20
// MCU-TX (sendet an L76K-RX)  -> GPIO21
static constexpr int GPS_RX_PIN = 20;  // ESP32-C6 RX  <- L76K TX
static constexpr int GPS_TX_PIN = 21;  // ESP32-C6 TX  -> L76K RX
static constexpr uint32_t GPS_BAUD   = 9600;

HardwareSerial GPSSerial(1);  // UART1 auf dem ESP32
TinyGPSPlus gps;

static void displayInfo() {
  Serial.print(F("Location: "));
  if (gps.location.isValid()) {
    double lat = gps.location.lat();
    double lng = gps.location.lng();

    Serial.print(lat, 6);
    Serial.print(F(","));
    Serial.print(lng, 6);

    // Direkt den Google Maps Link ausgeben:
    Serial.print(F("  -> https://www.google.com/maps?q="));
    Serial.print(lat, 6);
    Serial.print(F(","));
    Serial.print(lng, 6);

  } else {
    Serial.print(F("INVALID"));
  }

  Serial.print(F("  Date/Time: "));
  if (gps.date.isValid()) {
    Serial.printf("%02u/%02u/%04u ", gps.date.month(), gps.date.day(), gps.date.year());
  } else {
    Serial.print(F("INVALID "));
  }

  if (gps.time.isValid()) {
    Serial.printf("%02u:%02u:%02u.%02u",
                  gps.time.hour(), gps.time.minute(), gps.time.second(), gps.time.centisecond());
  } else {
    Serial.print(F("INVALID"));
  }

  Serial.println();
}

void setup() {
  Serial.begin(115200);
  delay(200);

  // UART1 mit benutzerdefinierten Pins starten
  GPSSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);

  Serial.println(F("\nL76K / TinyGPSPlus – ESP32-C6 Test"));
  Serial.print(F("TinyGPSPlus v")); Serial.println(TinyGPSPlus::libraryVersion());
  Serial.printf("UART1 @ %lu Bd, RX=%d, TX=%d\n", GPS_BAUD, GPS_RX_PIN, GPS_TX_PIN);

  // Optional: falls das L76K-Board einen EN/POWER-Pin hat, hier als OUTPUT/HIGH setzen.
  // pinMode(EN_PIN, OUTPUT); digitalWrite(EN_PIN, HIGH);
}

void loop() {
  // NMEA einlesen und dekodieren
  while (GPSSerial.available()) {
    if (gps.encode(GPSSerial.read())) {
      displayInfo();           // bei jedem kompletten Datensatz ausgeben
    }
  }

  // Einfache Verkabelungs-/Baud-Rate-Prüfung
  static uint32_t t0 = millis();
  if (millis() - t0 > 5000) {
    t0 = millis();
    if (gps.charsProcessed() < 10) {
      Serial.println(F("No GPS detected: check wiring and baud (should be 9600)."));
    }
    } 
}