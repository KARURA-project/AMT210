#include "AMT203.h"

AMT203::AMT203(uint8_t csPin, uint32_t spiClock, SPIClass *spi) {
  _cs = csPin;
  _spiClock = spiClock;
  _spi = spi;
}

void AMT203::begin() {
  pinMode(_cs, OUTPUT);
  digitalWrite(_cs, HIGH);
  _spi->begin();
}

uint8_t AMT203::spiTransfer(uint8_t val) {
  _spi->beginTransaction(SPISettings(_spiClock, MSBFIRST, SPI_MODE0));
  digitalWrite(_cs, LOW);
  uint8_t resp = _spi->transfer(val);
  digitalWrite(_cs, HIGH);
  delayMicroseconds(20); // datasheet推奨のウェイト
  _spi->endTransaction();
  return resp;
}

uint16_t AMT203::readPositionRaw() {
  uint8_t retryCnt = 10;
  uint8_t timeOutCnt = 100;

  for (uint8_t i = 0; i < retryCnt; i++) {
    uint8_t resp = RESP_WAIT;
    spiTransfer(CMD_RD_POS);
    for (uint8_t j = 0; j < timeOutCnt; j++) {
      resp = spiTransfer(CMD_NOP);
      if (resp != RESP_WAIT) break;
    }
    if (resp != RESP_RD_POS) {
      delayMicroseconds(20);
      continue;
    }
    uint8_t msb = spiTransfer(CMD_NOP);
    uint8_t lsb = spiTransfer(CMD_NOP);
    uint16_t pos = ((uint16_t)(msb & 0x0F) << 8) | lsb;
    return pos & 0x0FFF;
  }
  return 0xFFFF;
}

float AMT203::readAngleDegrees() {
  uint16_t pos = readPositionRaw();
  if (pos == 0xFFFF) return NAN;
  return (pos / 4096.0f) * 360.0f;
}

bool AMT203::setZero() {
  uint8_t resp;
  spiTransfer(CMD_SET_ZERO);

  do {
    resp = spiTransfer(CMD_NOP);
  } while (resp == RESP_WAIT);

  return (resp == RESP_ZERO_OK);
}

void AMT203::reset() {
  _spi->end();
  _spi->begin();
}
