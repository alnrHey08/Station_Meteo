// ATmega328P (8 MHz interne) + SHT35 (0x45) + OLED 0.96" (0x78 -> 0x3C)
// Librairie : SSD1306Ascii (Bill Greiman)

#include <Wire.h>
#include "SSD1306Ascii.h"
#include "SSD1306AsciiWire.h"

#define SHT35_ADDR 0x45
#define OLED_ADDR  0x3C

SSD1306AsciiWire oled;

uint8_t crc8(uint8_t a, uint8_t b) {
  uint8_t crc = 0xFF;
  uint8_t d[2] = {a, b};
  for (uint8_t i = 0; i < 2; i++) {
    crc ^= d[i];
    for (uint8_t j = 0; j < 8; j++)
      crc = (crc & 0x80) ? (crc << 1) ^ 0x31 : (crc << 1);
  }
  return crc;
}

bool lireSHT35(float &t, float &h) {
  Wire.beginTransmission(SHT35_ADDR);
  Wire.write(0x24);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;
  delay(20);
  if (Wire.requestFrom(SHT35_ADDR, 6) != 6) return false;
  uint8_t d[6];
  for (uint8_t i = 0; i < 6; i++) d[i] = Wire.read();
  if (crc8(d[0], d[1]) != d[2] || crc8(d[3], d[4]) != d[5]) return false;
  t = -45.0 + 175.0 * (uint16_t)((d[0] << 8) | d[1]) / 65535.0;
  h = 100.0 * (uint16_t)((d[3] << 8) | d[4]) / 65535.0;
  return true;
}

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Wire.setClock(100000L);

  oled.begin(&Adafruit128x64, OLED_ADDR);
  oled.setFont(System5x7);
  oled.clear();
  oled.println(F("Demarrage..."));

  Serial.println(F("=== SHT35 + OLED ==="));
  delay(500);
}

void loop() {
  float t, h;

  oled.clear();
  oled.set1X();
  oled.println(F("     SHT35"));
  oled.println();

  if (lireSHT35(t, h)) {
    oled.set2X();
    oled.print(F("T "));
    oled.print(t, 1);
    oled.println(F(" C"));
    oled.println();
    oled.print(F("H "));
    oled.print(h, 1);
    oled.println(F(" %"));

    Serial.print(F("OLED -> T = "));
    Serial.print(t, 1);
    Serial.print(F(" C   H = "));
    Serial.print(h, 1);
    Serial.println(F(" %"));
  } else {
    oled.println(F("Erreur capteur"));
    Serial.println(F("Erreur capteur"));
  }

  delay(2000);
}