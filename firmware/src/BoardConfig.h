#pragma once

#include <cstdint>

/// Connections on the Teensy. The full pin map is in specs/architecture.md.
namespace klavikist::board {

constexpr uint8_t STATUS_LED_PIN = 13;

constexpr uint8_t CODEC_ADDRESS = 0x0A;
constexpr uint8_t DISPLAY_ADDRESS = 0x3C;
constexpr uint32_t I2C_CLOCK_HZ = 400000;

constexpr uint32_t SERIAL_BAUD = 115200;

}  // namespace klavikist::board
