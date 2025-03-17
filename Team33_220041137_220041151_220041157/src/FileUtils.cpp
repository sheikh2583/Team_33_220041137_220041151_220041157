#include "FileUtils.h"
#include <filesystem>
#include <stdexcept> // For std::runtime_error

std::string getFullPath(const std::string& filename) {
    std::filesystem::path cwd = std::filesystem::current_path();
    std::filesystem::path assetsDir;

    // Check if "assets" exists in the current directory
    if (std::filesystem::exists(cwd / "assets")) {
        assetsDir = cwd / "assets";
    }
    // Check if "assets" exists in the parent directory (e.g., when running from build/)
    else if (std::filesystem::exists(cwd.parent_path() / "assets")) {
        assetsDir = cwd.parent_path() / "assets";
    }
    else {
        throw std::runtime_error("Assets directory not found!");
    }

    // Combine with the filename
    return (assetsDir / filename).string();
}