#include "handlers/LogHandler.hpp"

#include "handlers/settings/Settings.hpp"
#include "utils/FileUtils.hpp"

template<typename ...Args>
void LogHandler::info(format::FmtStr<Args...> str, Args && ...args) {
  if (Settings::isKeepingOwnLog()) writeToFile(LogLevel.Info, fmt::format(str, std::forward<Args>(args)...));
  log::info(str, std::forward<Args>(args)...);
}

template <typename... Args>
void LogHandler::warn(format::FmtStr<Args...> str, Args&&... args) {
  if (Settings::isKeepingOwnLog()) writeToFile(LogLevel.Warn, fmt::format(str, std::forward<Args>(args)...));
  log::warn(str, std::forward<Args>(args)...);
}

template <typename... Args>
void LogHandler::error(format::FmtStr<Args...> str, Args&&... args) {
  if (Settings::isKeepingOwnLog()) writeToFile(LogLevel.Error, fmt::format(str, std::forward<Args>(args)...));
  log::error(str, std::forward<Args>(args)...);
}

void LogHandler::init() {
  FileUtils::tryWriteString(PATH, "");
}

void LogHandler::writeToFile(std::string level, std::string logStr) {
  std::ofstream file(PATH.string(), std::ios::app);
  if (!file) return;

  file << asp::SystemTime::now().format("[{:%H:%M:%S %Y-%m-%d}]");
  file << " " + utils::string::toUpper(level) + " ";
  file << logStr << std::endl;

  file.close();
}

std::string LogHandler::getLog() {
  const auto [success, log] = FileUtils::tryReadString(PATH, false);
  if (!success) return "";
  return log;
}
