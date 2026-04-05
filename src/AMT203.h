#ifndef AMT203_H
#define AMT203_H

#include <Arduino.h>
#include <SPI.h>

class AMT203 {
public:
  AMT203(uint8_t csPin, uint32_t spiClock, SPIClass *spi);

  void begin();
  uint16_t readPositionRaw();   // 12bit値 (0–4095)
  float readAngleDegrees();     // 角度 [°]
  bool setZero();               // 現在位置をゼロ点に設定
  void reset();                 // SPI通信再初期化

private:
  uint8_t _cs;
  uint32_t _spiClock;
  SPIClass *_spi;

  static const uint8_t CMD_NOP      = 0x00;
  static const uint8_t CMD_RD_POS   = 0x10;
  static const uint8_t CMD_SET_ZERO = 0x70;
  static const uint8_t RESP_WAIT    = 0xA5;
  static const uint8_t RESP_RD_POS  = 0x10;
  static const uint8_t RESP_ZERO_OK = 0x80;

  uint8_t spiTransfer(uint8_t val);
};

#endif
