/*
 * Project: ESP32 Multi I2C ADS1115 Reader
 * Description: Code to read multiple ADS1115 ADCs across dual I2C buses on ESP32/ESP32-S3.
 * Author: Alejandro Rebolledo (arebolledo@udd.cl)
 * License: Creative Commons Attribution-NonCommercial 4.0 International (CC BY-NC 4.0)
 *
 * DISCLAIMER / DESCARGO DE RESPONSABILIDAD:
 * This software is provided "as is", without warranty of any kind, express or implied,
 * including but not limited to the warranties of merchantability, fitness for a particular
 * purpose and noninfringement. In no event shall the authors or copyright holders be liable
 * for any claim, damages or other liability, whether in an action of contract, tort or otherwise,
 * arising from, out of or in connection with the software or the use or other dealings in the
 * software.
 * 
 * Este software se proporciona "tal cual", sin garantía de ningún tipo, expresa o implícita,
 * incluyendo pero no limitado a las garantías de comerciabilidad, idoneidad para un propósito
 * particular y no infracción. En ningún caso los autores o titulares de los derechos de autor
 * serán responsables de ninguna reclamación, daños u otra responsabilidad, ya sea en una acción
 * de contrato, agravio o de otro modo, que surja de, fuera de o en conexión con el software
 * o el uso u otro trato en el software.
 * 
 * Use this code at your own risk. / El uso de este código es bajo su propio riesgo.
 */

#include <Wire.h>
#include <Adafruit_ADS1X15.h>

// ------------ PIN CONFIG (ADJUST HERE) ------------
#define I2C0_SDA  8   // Tested good on many ESP32-S3 boards
#define I2C0_SCL  9
#define I2C1_SDA  10
#define I2C1_SCL  11
// If you want to test classic ESP32-style pins:
// #define I2C0_SDA 21
// #define I2C0_SCL 22
// #define I2C1_SDA 18
// #define I2C1_SCL 19
// --------------------------------------------------

// I2C buses
TwoWire I2C_0 = TwoWire(0);
TwoWire I2C_1 = TwoWire(1);

// ADS1115 devices: 2 buses x 4 possible addresses
const uint8_t NUM_BUSES = 2;
const uint8_t NUM_ADS   = 4;
const uint8_t ADS_ADDRESSES[NUM_ADS] = {0x48, 0x49, 0x4A, 0x4B};

Adafruit_ADS1115 ads[NUM_BUSES][NUM_ADS];
bool ads_ok[NUM_BUSES][NUM_ADS] = { false };

TwoWire* buses[NUM_BUSES] = { &I2C_0, &I2C_1 };
const char* BUS_NAMES[NUM_BUSES] = { "I2C_0", "I2C_1" };

void scanBus(const char* name, TwoWire &bus) {
  byte error, address;
  int nDevices = 0;

  Serial.print("Scanning ");
  Serial.println(name);

  for (address = 1; address < 127; address++) {
    bus.beginTransmission(address);
    error = bus.endTransmission();
    if (error == 0) {
      Serial.print("  I2C device found at 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      Serial.println();
      nDevices++;
    }
  }

  if (nDevices == 0) {
    Serial.println("  No I2C devices found.\n");
  } else {
    Serial.println("  Scan done.\n");
  }
}

void initI2C() {
  Serial.println("[INFO] Initializing I2C buses...");

  I2C_0.begin(I2C0_SDA, I2C0_SCL, 400000);
  I2C_1.begin(I2C1_SDA, I2C1_SCL, 400000);

  Serial.println("[INFO] I2C buses initialized.\n");
}

void initADSAll() {
  Serial.println("[INFO] Initializing all ADS1115 devices...");

  for (uint8_t b = 0; b < NUM_BUSES; b++) {
    for (uint8_t i = 0; i < NUM_ADS; i++) {
      uint8_t addr = ADS_ADDRESSES[i];

      Serial.print("  Trying ");
      Serial.print(BUS_NAMES[b]);
      Serial.print(" @ 0x");
      if (addr < 16) Serial.print("0");
      Serial.print(addr, HEX);
      Serial.print(" ... ");

      ads_ok[b][i] = ads[b][i].begin(addr, buses[b]);

      if (ads_ok[b][i]) {
        Serial.println("OK");
      } else {
        Serial.println("FAILED");
      }
    }
  }

  Serial.println("[INFO] ADS1115 initialization done.\n");
}

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println();
  Serial.println("ESP32-S3 dual I2C test with multiple ADS1115");

  initI2C();

  // Optional: scan both I2C buses for debug
  scanBus("I2C_0", I2C_0);
  scanBus("I2C_1", I2C_1);

  initADSAll();

  Serial.println("Setup finished.\n");
}

void loop() {
  // For each bus and each ADS address, print AIN0..AIN3 if initialized
  for (uint8_t b = 0; b < NUM_BUSES; b++) {
    Serial.println("==================================================");
    Serial.print("Bus: ");
    Serial.println(BUS_NAMES[b]);

    for (uint8_t i = 0; i < NUM_ADS; i++) {
      uint8_t addr = ADS_ADDRESSES[i];

      if (!ads_ok[b][i]) {
        Serial.print("  ADS1115 @ 0x");
        if (addr < 16) Serial.print("0");
        Serial.print(addr, HEX);
        Serial.println(" NOT initialized, skipping.");
        continue;
      }

      // Read 4 single-ended channels
      int16_t adc0 = ads[b][i].readADC_SingleEnded(0);
      int16_t adc1 = ads[b][i].readADC_SingleEnded(1);
      int16_t adc2 = ads[b][i].readADC_SingleEnded(2);
      int16_t adc3 = ads[b][i].readADC_SingleEnded(3);

      float volts0 = ads[b][i].computeVolts(adc0);
      float volts1 = ads[b][i].computeVolts(adc1);
      float volts2 = ads[b][i].computeVolts(adc2);
      float volts3 = ads[b][i].computeVolts(adc3);

      Serial.println("--------------------------------------------------");
      Serial.print("ADS1115 @ 0x");
      if (addr < 16) Serial.print("0");
      Serial.print(addr, HEX);
      Serial.println(" readings:");

      Serial.print("  AIN0: "); Serial.print(adc0); Serial.print("  "); Serial.print(volts0, 6); Serial.println(" V");
      Serial.print("  AIN1: "); Serial.print(adc1); Serial.print("  "); Serial.print(volts1, 6); Serial.println(" V");
      Serial.print("  AIN2: "); Serial.print(adc2); Serial.print("  "); Serial.print(volts2, 6); Serial.println(" V");
      Serial.print("  AIN3: "); Serial.print(adc3); Serial.print("  "); Serial.print(volts3, 6); Serial.println(" V");
    }

    Serial.println();
  }

  // Small delay only to avoid flooding Serial
  delay(1000);
}
