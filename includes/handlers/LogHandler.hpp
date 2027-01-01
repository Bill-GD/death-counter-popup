#pragma once

#include "Geode/Geode.hpp"
#include "settings/Settings.hpp"

using namespace geode::prelude;

struct LogLevel {
  static constexpr std::string_view Info = "info";
  static constexpr std::string_view Warn = "warn";
  static constexpr std::string_view Error = "error";
};

class LogHandler {
  const static inline auto PATH = Mod::get()->getSaveDir() / "log.txt";

public:
  template<typename ...Args>
  static void info(format::FmtStr<Args...> fmtStr, Args && ...args) {
    log::info(fmtStr, std::forward<Args>(args)...);
    if (Settings::isKeepingOwnLog()) writeToFile(std::string(LogLevel::Info), fmt::format(fmtStr, std::forward<Args>(args)...));
  }

  template <typename... Args>
  static void warn(format::FmtStr<Args...> fmtStr, Args&&... args) {
    log::warn(fmtStr, std::forward<Args>(args)...);
    if (Settings::isKeepingOwnLog()) writeToFile(std::string(LogLevel::Warn), fmt::format(fmtStr, std::forward<Args>(args)...));
  }

  template <typename... Args>
  static void error(format::FmtStr<Args...> fmtStr, Args&&... args) {
    log::error(fmtStr, std::forward<Args>(args)...);
    if (Settings::isKeepingOwnLog()) writeToFile(std::string(LogLevel::Error), fmt::format(fmtStr, std::forward<Args>(args)...));
  }

  static void init();
  static void writeToFile(const std::string& level, const std::string& logStr);
  static std::string getLog();
};
