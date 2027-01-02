#pragma once

#include <filesystem>

enum class DiscStorage { Unknown, Shared, Separate };

inline DiscStorage discStorage(const std::filesystem::path &selected, const std::filesystem::path &staged)
{
    namespace fs = std::filesystem;
    std::error_code ec;
    if (!fs::is_regular_file(staged, ec) || !fs::is_regular_file(selected, ec))
        return DiscStorage::Unknown;
    const bool shared = fs::equivalent(selected, staged, ec);
    if (ec)
        return DiscStorage::Unknown;
    return shared ? DiscStorage::Shared : DiscStorage::Separate;
}
