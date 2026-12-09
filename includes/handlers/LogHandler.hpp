#pragma once

#include "Geode/Geode.hpp"

using namespace geode::prelude;

struct LogLevel {
  static constexpr std::string_view Info = "info";
  static constexpr std::string_view Warn = "warn";
  static constexpr std::string_view Error = "error";
};

class LogHandler {
  const static inline auto PATH = Mod::get()->getSaveDir() / "log.txt";
  
public:
  template <typename... Args>
  static void info(format::FmtStr<Args...> str, Args&&... args);

  template <typename... Args>
  static void warn(format::FmtStr<Args...> str, Args&&... args);

  template <typename... Args>
  static void error(format::FmtStr<Args...> str, Args&&... args);

  static void init();
  static void writeToFile(std::string level, std::string logStr);
  static std::string getLog();
};
