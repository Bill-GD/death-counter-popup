#include "handlers/LogHandler.hpp"

#include "handlers/settings/Settings.hpp"
#include "ui/DCPLogOverlay.hpp"
#include "utils/FileUtils.hpp"

void LogHandler::init() {
  FileUtils::tryWriteString(PATH, "");
}

void LogHandler::writeToFile(const std::string& level, const std::string& logStr) {
  if (!Settings::isKeepingOwnLog()) return;

  std::ofstream file(PATH.string(), std::ios::app);
  if (!file) return;

  file << asp::SystemTime::now().format("[{:%H:%M:%S %Y-%m-%d}]");
  file << " " + string::toUpper(level) + " ";
  file << logStr << std::endl;

  file.close();

  if (const auto logOverlay = DCPLogOverlay::get(); logOverlay) {
    logOverlay->loadLog();
  }
}

std::string LogHandler::getLog() {
  if (!Settings::isKeepingOwnLog()) return "";

  const auto [success, log] = FileUtils::tryReadString(PATH, false);
  if (!success) return "";
  return log;
}
