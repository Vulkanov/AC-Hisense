#pragma once

#include <cstdint>

namespace esphome {
namespace ac_hi {

// The wind speed is independent of the Quiet preset flag (0x66 byte 36 bit 2).
// A QUIET speed is status wind=10, while the separate Quiet preset is reported
// with wind=2 and the Quiet Mode flag set. Do not combine these two fields.
//
// NOTE: the enumerators are prefixed with WIND_ on purpose. Arduino cores
// (ESP8266/ESP32 with framework: arduino) define the function-like object
// macros HIGH and LOW in Arduino.h; an enumerator named LOW or HIGH would be
// replaced by 0x0/0x1 by the preprocessor and the enum would fail to compile.
enum class WindSpeed : uint8_t { WIND_AUTO, WIND_QUIET, WIND_LOW, WIND_MEDIUM, WIND_HIGH, WIND_TURBO };

constexpr WindSpeed decode_wind_code(uint8_t raw_wind) {
  switch (raw_wind) {
    case 10: return WindSpeed::WIND_QUIET;
    case 12: return WindSpeed::WIND_LOW;
    case 14: return WindSpeed::WIND_MEDIUM;
    case 16: return WindSpeed::WIND_HIGH;
    case 18: return WindSpeed::WIND_TURBO;
    default: return WindSpeed::WIND_AUTO;  // 0/1/2 and unknown values
  }
}

// The one-shot 0x65 TX wind byte is a command code, not the 0x66 status code.
constexpr uint8_t encode_wind_action(WindSpeed speed) {
  switch (speed) {
    case WindSpeed::WIND_QUIET:  return 0x0B;  // status 10
    case WindSpeed::WIND_LOW:    return 0x0D;  // status 12
    case WindSpeed::WIND_MEDIUM: return 0x0F;  // status 14
    case WindSpeed::WIND_HIGH:   return 0x11;  // status 16
    case WindSpeed::WIND_TURBO:  return 0x13;  // status 18
    default:                     return 0x01;  // status 0/1/2
  }
}

}  // namespace ac_hi
}  // namespace esphome
