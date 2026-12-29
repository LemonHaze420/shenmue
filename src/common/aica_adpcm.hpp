#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace shenmue {
constexpr std::int16_t ExpandAicaPcm8(std::uint8_t value) {
    return static_cast<std::int16_t>(static_cast<std::int8_t>(value)) * 256;
}

void DecodeYamahaAdpcm(const std::uint8_t *input, std::size_t bytes, std::vector<std::uint8_t> &output);
}
