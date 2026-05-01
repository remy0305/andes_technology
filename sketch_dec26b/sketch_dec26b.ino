#include <Arduino.h>
#include <Wire.h>
#include <math.h>   // for isfinite()

#define REG_THERMISTOR   0x0E
#define REG_PIXEL_START  0x80

uint8_t g_addr = 0;

bool i2cProbe(uint8_t addr) {
  Wire.beginTransmission(addr);
  return (Wire.endTransmission(true) == 0);
}

uint16_t read16(uint8_t addr, uint8_t reg) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.endTransmission(false);

  Wire.requestFrom((uint8_t)addr, (size_t)2, (uint8_t)true);
  if (Wire.available() < 2) return 0xFFFF;

  uint8_t l = Wire.read();
  uint8_t h = Wire.read();
  return ((uint16_t)h << 8) | l; // little-endian (L then H)
}

// 12-bit signed value in bit0..11
static inline int16_t amg8833_raw12(int16_t v) {
  v &= 0x0FFF;
  if (v & 0x0800) v -= 0x1000;
  return v;
}

// Pixel: 0.25°C/LSB
static inline float pixel_to_c(int16_t raw16) {
  int16_t v = amg8833_raw12(raw16);
  return (float)v * 0.25f;
}

// Thermistor: 0.0625°C/LSB
static inline float therm_to_c(int16_t raw16) {
  int16_t v = amg8833_raw12(raw16);
  return (float)v * 0.0625f;
}

bool readPixels(uint8_t addr, float out[64]) {
  Wire.beginTransmission(addr);
  Wire.write(REG_PIXEL_START);
  if (Wire.endTransmission(false) != 0) return false;

  Wire.requestFrom((uint8_t)addr, (size_t)128, (uint8_t)true);
  if (Wire.available() < 128) return false;

  for (int i = 0; i < 64; i++) {
    uint8_t l = Wire.read();
    uint8_t h = Wire.read();
    int16_t raw = (int16_t)((h << 8) | l);
    out[i] = pixel_to_c(raw);
  }
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(200);

  Wire.begin();
  Wire.setClock(400000); // ✅ 400kHz, 讀 128 bytes 更穩

  Serial.println("Scanning AMG8833 I2C address...");
  if (i2cProbe(0x68)) g_addr = 0x68;
  else if (i2cProbe(0x69)) g_addr = 0x69;

  if (g_addr == 0) {
    Serial.println("❌ AMG8833 not found at 0x68/0x69");
    while (1) delay(100);
  }

  Serial.print("✅ Found AMG8833 at 0x");
  Serial.println(g_addr, HEX);

  // warm up
  Serial.println("Warming up (15s)...");
  delay(15000);

  // thermistor sanity check
  uint16_t t = read16(g_addr, REG_THERMISTOR);
  if (t == 0xFFFF) {
    Serial.println("❌ Thermistor read failed");
  } else {
    float therm = therm_to_c((int16_t)t);
    Serial.print("Thermistor = ");
    Serial.println(therm, 2);
  }

  Serial.println("Output format: 64 values CSV per line (8x8), unit: Celsius");
  Serial.println("----");
}

void loop() {
  float px[64];

  if (!readPixels(g_addr, px)) {
    Serial.println("ERR: Pixel read failed (I2C not enough bytes)");
    delay(1000);
    return;
  }

  // ✅ 單行 CSV：避免大量 tab/換行造成 Serial 看起來亂碼
  for (int i = 0; i < 64; i++) {
    float v = px[i];
    if (!isfinite(v)) v = -999.0f; // 防呆：NaN/Inf 直接替換

    Serial.print(v, 2);
    if (i != 63) Serial.print(',');
  }
  Serial.println();

  delay(1000); // ✅ 降低輸出頻率，避免 Serial buffer 壓力
}
