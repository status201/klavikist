#include "I2cBus.h"

#include <Wire.h>

namespace klavikist {

bool isI2cDevicePresent(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

}  // namespace klavikist
