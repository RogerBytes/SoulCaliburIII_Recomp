#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace sc3
{
    bool readDds(const std::string &path, uint32_t &width, uint32_t &height, std::vector<std::vector<uint8_t>> &blocks,
                 std::vector<uint32_t> &rgba, std::vector<std::vector<uint32_t>> &levels, std::string &why, bool keepCompressed = true);
}
