#pragma once

#include <cstdint>

namespace binary_format {
inline constexpr char MAGIC[4] = {'L', 'S', 'T', '1'};
inline constexpr uint32_t VERSION = 1;
inline constexpr uint32_t MAX_NODES = 1'000'000;
inline constexpr uint32_t MAX_DATA_LEN = 1000;
} // namespace binary_format
