#include <Wire.h>

// Temporary diagnostic. This sketch uses I2C0 directly, not QMK or an OLED library.
// VCC is expected to be connected to 3V3 (external power), not to a GPIO.
static const uint8_t SDA_PIN = 0, SCL_PIN = 1;

static uint8_t sendCommands(uint8_t addr, const uint8_t *cmds, size_t count) {
  Wire.beginTransmission(addr);
  Wire.write((uint8_t)0x00);
  Wire.write(cmds, count);
  return Wire.endTransmission();
}

static void testPanel(uint8_t addr) {
  // SSD1306 128x32, internal charge pump, all pixels on (ignores graphic RAM).
  const uint8_t init[] = {
    0xAE, 0xD5, 0x80, 0xA8, 0x1F, 0xD3, 0x00, 0x40,
    0x8D, 0x14, 0x20, 0x00, 0xA1, 0xC8, 0xDA, 0x02,
    0x81, 0x7F, 0xD9, 0xF1, 0xDB, 0x40, 0xA4, 0xA6, 0xAF
  };
  uint8_t status = sendCommands(addr, init, sizeof(init));
  Serial.print("SSD1306 init result: "); Serial.println(status);
  if (status != 0) return;
  const uint8_t allOn[] = {0xA5, 0xAF};
  const uint8_t allOff[] = {0xAE};
  Serial.println("ALL PIXELS ON for 2 seconds");
  Serial.print("ON result: "); Serial.println(sendCommands(addr, allOn, sizeof(allOn)));
  delay(2000);
  Serial.print("OFF result: "); Serial.println(sendCommands(addr, allOff, sizeof(allOff)));
  delay(500);
}

void setup() {
  Serial.begin(115200);
  Wire.setSDA(SDA_PIN);
  Wire.setSCL(SCL_PIN);
  Wire.begin();
  Wire.setClock(100000);
  delay(400);
}

void loop() {
  Serial.println("\n=== M9 I2C0 OLED HARDWARE TEST (GP0 SDA, GP1 SCL) ===");
  Serial.print("Idle SDA = "); Serial.print(digitalRead(SDA_PIN));
  Serial.print("  SCL = "); Serial.println(digitalRead(SCL_PIN));
  uint8_t found = 0, oled = 0;
  for (uint8_t addr = 0x08; addr <= 0x77; ++addr) {
    Wire.beginTransmission(addr);
    uint8_t status = Wire.endTransmission();
    if (status == 0) {
      Serial.print("ACK at 0x"); Serial.println(addr, HEX);
      ++found;
      if (addr == 0x3C || addr == 0x3D) oled = addr;
    }
  }
  Serial.print("Active I2C addresses: "); Serial.println(found);
  if (oled) {
    Serial.print("OLED address 0x"); Serial.println(oled, HEX);
    testPanel(oled);
  } else {
    Serial.println("No ACK from OLED at 0x3C or 0x3D");
  }
  delay(2500);
}
