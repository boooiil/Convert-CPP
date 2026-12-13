#include "DirectoryUtils.h"

#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

#include "../utils/logging/Logger.h"
#include "ListUtils.h"

std::vector<std::filesystem::directory_entry> DirectoryUtils::getFilesInCWD() {
  std::vector<std::filesystem::directory_entry> files;
  for (const auto &entry :
       std::filesystem::directory_iterator(std::filesystem::current_path())) {
    if (entry.is_regular_file()) {
      files.push_back(entry);
    }
  }
  return files;
}

std::vector<std::filesystem::directory_entry>
DirectoryUtils::getFilesInCWDWithExt(std::string ext) {
  std::vector<std::filesystem::directory_entry> files;
  for (const auto &entry :
       std::filesystem::directory_iterator(std::filesystem::current_path())) {
    if (entry.is_regular_file() && entry.path().extension() == ext) {
      files.push_back(entry);
    }
  }
  return files;
}

std::vector<std::filesystem::directory_entry>
DirectoryUtils::getFilesInCWDWithExt(std::vector<const char *> exts) {
  std::vector<std::filesystem::directory_entry> files;
  for (const auto &entry :
       std::filesystem::directory_iterator(std::filesystem::current_path())) {
    if (entry.is_regular_file()) {
      for (std::string ext : exts) {
        if (entry.path().extension() == ext) {
          files.push_back(entry);
        }
      }
    }
  }

  return files;
}

std::vector<std::filesystem::directory_entry>
DirectoryUtils::getFilesInDirectory(std::string path) {
  std::vector<std::filesystem::directory_entry> files;
  for (const auto &entry : std::filesystem::directory_iterator(path)) {
    if (entry.is_regular_file()) {
      files.push_back(entry);
    }
  }
  return files;
}

std::vector<std::filesystem::directory_entry>
DirectoryUtils::getFilesInDirectory(std::string path, std::string ext) {
  std::vector<std::filesystem::directory_entry> files;
  for (const auto &entry : std::filesystem::directory_iterator(path)) {
    if (entry.is_regular_file() && entry.path().extension() == ext) {
      files.push_back(entry);
    }
  }
  return files;
}

std::vector<std::filesystem::directory_entry>
DirectoryUtils::getFilesInDirectory(std::string path,
                                    std::vector<const char *> exts) {
  std::vector<std::filesystem::directory_entry> files;

  std::filesystem::path n_path;
  std::filesystem::directory_entry dir(path);

  if (!dir.is_directory()) {
    n_path = dir.path().parent_path();
  } else {
    n_path = std::filesystem::path(path);
  }

  for (const auto &entry : std::filesystem::directory_iterator(dir)) {
    if (entry.is_regular_file()) {
      for (std::string ext : exts) {
        if (entry.path().extension() == ext) {
          files.push_back(entry);
        }
      }
    }
  }

  return files;
}

std::vector<std::filesystem::directory_entry>
DirectoryUtils::findFileInSubdir(std::string filename) {
  std::vector<std::filesystem::directory_entry> files;
  std::filesystem::path cwd = std::filesystem::current_path();
  for (const auto &entry : std::filesystem::recursive_directory_iterator(
           std::filesystem::current_path())) {
    if (entry.path().parent_path() != cwd && entry.is_regular_file() &&
        entry.path().filename() == filename) {
      files.push_back(entry);
    }
  }
  return files;
}

bool DirectoryUtils::createDir(std::string path) {
  if (std::filesystem::exists(path)) {
    return true;
  }

  try {
    std::filesystem::create_directory(path);
    return true;
  } catch (const std::exception &err) {
    LOG_DEBUG(Logger::Priority::INFO, err.what());
    return false;
  }
}

bool DirectoryUtils::createDir(std::string path, bool recursive) {
  if (!recursive) {
    return createDir(path);
  }

  std::vector<std::string> paths =
      ListUtils::splitv(path, std::regex(R"(\|/)"));
  std::string built_path;

  for (std::string dir : paths) {
    if (!createDir(built_path)) {
      return false;
    }
    // can use std::filesystem::preferred_separator
    built_path += dir + "/";
  }

  return true;
}

std::vector<std::filesystem::directory_entry>
DirectoryUtils::collectSubdirContainingExt(std::string path, std::string ext) {

  std::vector<std::filesystem::directory_entry> result;

  for (const auto &entry : std::filesystem::directory_iterator(path)) {

    std::cout << entry << std::endl;

    if (entry.is_directory() && dirHasFileExt(entry.path().string(), ext)) {
      result.push_back(entry);
    }
  }

  return result;
}

std::vector<std::filesystem::directory_entry>
DirectoryUtils::collectSubdirContainingExt(std::string path,
                                           std::vector<std::string> ext) {
  std::cout << path << std::endl;
  std::cout << ListUtils::join(ext, ", ") << std::endl;

  std::vector<std::filesystem::directory_entry> result;

  for (const auto &entry : std::filesystem::directory_iterator(path)) {
    if (entry.is_directory() && dirHasFileExt(entry.path().string(), ext)) {
      result.push_back(entry);
    }
  }

  return result;
}

bool DirectoryUtils::dirHasFileExt(std::string path, std::string ext) {
  for (const auto &entry : std::filesystem::directory_iterator(path)) {
    if (entry.is_regular_file() && entry.path().extension() == ext) {
      return true;
    }
  }

  return false;
}

bool DirectoryUtils::dirHasFileExt(std::string path,
                                   std::vector<std::string> ext) {
  for (const auto &entry : std::filesystem::directory_iterator(path)) {
    if (entry.is_regular_file() &&
        ListUtils::contains(ext, entry.path().extension().generic_string())) {
      return true;
    }
  }

  return false;
}