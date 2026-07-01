#line 1 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/.arduino-cli/user/libraries/ArduinoJson/extras/tests/Helpers/Literals.hpp"
// ArduinoJson - https://arduinojson.org
// Copyright © 2014-2026, Benoit BLANCHON
// MIT License

#pragma once

#include <string>

// the space before _s is required by GCC 4.8
inline std::string operator"" _s(const char* str, size_t len) {
  return std::string(str, len);
}
