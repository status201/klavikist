#pragma once

#include <cstdint>

namespace klavikist {

/// True when a device answers at this address on the main I2C bus.
bool isI2cDevicePresent(uint8_t address);

}  // namespace klavikist
