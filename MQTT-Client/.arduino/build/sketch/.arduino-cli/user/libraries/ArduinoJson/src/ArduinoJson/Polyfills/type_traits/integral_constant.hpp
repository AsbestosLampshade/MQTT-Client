#line 1 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/.arduino-cli/user/libraries/ArduinoJson/src/ArduinoJson/Polyfills/type_traits/integral_constant.hpp"
// ArduinoJson - https://arduinojson.org
// Copyright © 2014-2026, Benoit BLANCHON
// MIT License

#pragma once

#include <ArduinoJson/Namespace.hpp>

ARDUINOJSON_BEGIN_PRIVATE_NAMESPACE

template <typename T, T v>
struct integral_constant {
  static const T value = v;
};

template <bool B>
using bool_constant = integral_constant<bool, B>;

using true_type = bool_constant<true>;
using false_type = bool_constant<false>;

ARDUINOJSON_END_PRIVATE_NAMESPACE
