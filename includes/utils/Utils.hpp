#pragma once

#include "Geode/Geode.hpp"

#include "handlers/LogHandler.hpp"

using namespace geode::prelude;

class Utils {
public:
  template <typename T>
  static std::pair<bool, T> tryParse(const matjson::Value& value) {
    const auto parseRes = value.as<T>();
    if (parseRes.isOk()) {
      return {true, parseRes.unwrap()};
    }
    LogHandler::warn("Failed to parse as '{}': {}", typeid(T).name(), parseRes.unwrapErr());
    return {false, T{}};
  }

  static std::pair<std::string, std::string> splitOnce(const std::string& str, const char& delimiter);
  static std::string padToPrecision(std::string str, int len);
  static std::string formatSizeString(int byte);
};
