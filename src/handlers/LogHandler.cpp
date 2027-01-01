#include "handlers/LogHandler.hpp"

#include "handlers/settings/Settings.hpp"
#include "ui/DCPLogOverlay.hpp"
#include "utils/FileUtils.hpp"

void LogHandler::init() {
  if (!Settings::isKeepingOwnLog()) return;
  FileUtils::tryWriteString(PATH, "");
}

void LogHandler::writeToFile(const std::string& level, const std::string& logStr) {
  if (!Settings::isKeepingOwnLog()) return;

  std::ofstream file(PATH.string(), std::ios::app);
  if (!file) return;

  const auto text = fmt::format(
    "{} {} {}",
    asp::SystemTime::now().format("[{:%H:%M:%S}]"),
    string::toUpper(level),
    logStr
  );

  file << text << std::endl;
  file.close();

  DCPLogOverlay::updateLog(text);
}

std::string LogHandler::getLog() {
  if (!Settings::isKeepingOwnLog()) return "";

  const auto [success, log] = FileUtils::tryReadString(PATH);
  if (!success) return "";
  return log;
}
