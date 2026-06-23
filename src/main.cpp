#include <Arduino.h>

#define RX_PIN 43

HardwareSerial rfidSerial(1);

String lastColor = "";
unsigned long lastPrintTime = 0;

String getCrystalColor(String id) {
  if (id == "30303030303030433333") return "BLACK";
  if (id == "30303030303030433041") return "RED";
  if (id == "30303030303030433046") return "PURPLE";
  if (id == "30303030303030433036") return "BLUE";
  if (id == "30303030303030433043") return "GREEN";
  if (id == "30303030303030433033") return "YELLOW";
  if (id == "30303030303030433030") return "WHITE";
  return "UNKNOWN";
}

void setup() {
  Serial.begin(115200);
  delay(2500);
  rfidSerial.begin(9600, SERIAL_8N1, RX_PIN, -1);
  Serial.println("=== SWGE Kyber Crystal Scanner Ready ===");
}

void loop() {
  if (rfidSerial.available() >= 14) {
    if (rfidSerial.read() == 0x02) {
      String tagID = "";
      for (int i = 0; i < 10; i++) {
        byte b = rfidSerial.read();
        tagID += String(b, HEX);
      }
      rfidSerial.read(); // checksum
      rfidSerial.read(); // end

      tagID.toUpperCase();
      String color = getCrystalColor(tagID);

      if (color != lastColor || (millis() - lastPrintTime > 3000)) {
        Serial.print("Kyber Crystal Detected: ");
        Serial.println(color);
        lastColor = color;
        lastPrintTime = millis();
      }
    }
  }
  delay(60);
}