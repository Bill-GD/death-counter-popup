#include "utils/FileUtils.hpp"

#include "asp/fs/File.hpp"
#include "asp/fs/fs.hpp"

bool FileUtils::tryWriteString(const asp::fs::PathView& filePath, const std::string& value) {
  for (int i = 0; i < 3; ++i) {
    auto res = file::writeString(filePath, value);
    if (res.isOk()) {
      return true;
    }
    log::warn("Write failed (attempt {}): {}", i + 1, res.unwrapErr());
  }
  return false;
}

bool FileUtils::tryWrite(const asp::fs::PathView& filePath, const matjson::Value& value) {
  return tryWriteString(filePath, value.dump(matjson::NO_INDENTATION));
}

std::pair<bool, matjson::Value> FileUtils::tryRead(const asp::fs::PathView& filePath, const bool shouldLog) {
  for (int i = 0; i < 3; ++i) {
    auto res = file::readJson(filePath);
    if (res.isOk()) {
      return {true, res.unwrap()};
    }
    if (shouldLog) log::warn("Read {} failed (attempt {}): {}", filePath.string(), i + 1, res.unwrapErr());
  }
  return {false, {}};
}

std::pair<bool, std::string> FileUtils::tryReadString(const asp::fs::PathView& filePath, const bool shouldLog) {
  for (int i = 0; i < 3; ++i) {
    auto res = file::readString(filePath);
    if (res.isOk()) {
      return {true, res.unwrap()};
    }
    if (shouldLog) log::warn("Read {} failed (attempt {}): {}", filePath.string(), i + 1, res.unwrapErr());
  }
  return {false, ""};
}

bool FileUtils::tryMove(const asp::fs::PathView& oldPath, const asp::fs::PathView& newPath) {
  if (const auto res = asp::fs::move(oldPath, newPath); res.isErr()) {
    log::error("Failed to move file: {}", res.unwrapErr().message());
    return false;
  }
  return true;
}

std::vector<asp::fs::Path> FileUtils::getAllFiles(const asp::fs::PathView& directoryPath) {
  const auto res = file::readDirectory(directoryPath);
  if (res.isErr()) {
    log::warn("Read directory failed: {}", res.unwrapErr());
    return {};
  }
  const auto& files = res.unwrap();
  return ranges::filter(
    files,
    [](auto const& file) {
      return file.isFile();
    }
  );
}

std::vector<asp::fs::Path> FileUtils::getAllDirectories(const asp::fs::PathView& directoryPath) {
  const auto res = file::readDirectory(directoryPath);
  if (res.isErr()) {
    log::warn("Read directory failed: {}", res.unwrapErr());
    return {};
  }
  const auto& files = res.unwrap();
  return ranges::filter(
    files,
    [](auto const& file) {
      return file.isDir();
    }
  );
}

bool FileUtils::tryRemoveFile(const asp::fs::PathView& filePath) {
  return asp::fs::removeFile(filePath).isOk();
}

bool FileUtils::tryRemoveDirectory(const asp::fs::PathView& directoryPath) {
  return asp::fs::removeDirAll(directoryPath).isOk();
}

int FileUtils::getDirectorySize(const asp::fs::PathView& dir) {
  int size = 0;
  auto iter = asp::fs::iterDirRecursive(dir);
  if (!iter) return size;

  for (auto res : iter.unwrap()) {
    if (!res) return size;
    if (auto& entry = res.unwrap(); entry.isFile()) {
      const auto metadataRes = entry.path.metadata();
      if (metadataRes.isErr()) continue;
      size += metadataRes.unwrap().size;
    }
  }
  return size;
}

asp::SystemTime FileUtils::getFileLastWriteTime(const asp::fs::PathView& path) {
  if (!path.isFile()) return {};

  const auto metadataRes = path.metadata();
  if (metadataRes.isErr()) return {};
  const auto latest = metadataRes.unwrap().modifiedAt.value_or(asp::SystemTime{});
  return latest;
}
