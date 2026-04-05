#include <SPI.h>
#include "AMT203.h"

#define RX_PIN 0
#define CS_PIN 1
#define SCK_PIN 2
#define TX_PIN 3

// SPIをポインタで渡す
AMT203 encoder(CS_PIN, 1500000, &SPI);

void setup() {
  Serial.begin(115200);
  SPI.setRX(RX_PIN);
  SPI.setSCK(SCK_PIN);
  SPI.setTX(TX_PIN);
  SPI.begin();
  encoder.begin();
  Serial.println("AMT203 SPI Encoder Test (Pointer SPI)");
}

void loop() {
  float angle = encoder.readAngleDegrees();

  if (isnan(angle)) {
    Serial.println("Read Error");
  } else {
    Serial.print("Angle: ");
    Serial.print(angle, 2);
    Serial.println(" deg");
  }

  delay(100);
}
