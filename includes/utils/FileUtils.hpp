#pragma once

#include "Geode/Geode.hpp"

using namespace geode::prelude;

class FileUtils {
public:
  static bool tryWriteString(const asp::fs::PathView& filePath, const std::string& value);
  static bool tryWrite(const asp::fs::PathView& filePath, const matjson::Value& value);
  static std::pair<bool, matjson::Value> tryRead(const asp::fs::PathView& filePath, bool shouldLog = true);
  static std::pair<bool, std::string> tryReadString(const asp::fs::PathView& filePath, bool shouldLog = true);
  static bool tryMove(const asp::fs::PathView& oldPath, const asp::fs::PathView& newPath);
  static std::vector<asp::fs::Path> getAllFiles(const asp::fs::PathView& directoryPath);
  static std::vector<asp::fs::Path> getAllDirectories(const asp::fs::PathView& directoryPath);
  static bool tryRemoveFile(const asp::fs::PathView& filePath);
  static bool tryRemoveDirectory(const asp::fs::PathView& directoryPath);

  static int getDirectorySize(const asp::fs::PathView& dir);
  static asp::SystemTime getFileLastWriteTime(const asp::fs::PathView& path);
};
