#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

bool dc_host_decode_ahx(const std::uint8_t *data, std::size_t bytes, std::vector<std::int16_t> &samples, std::uint32_t &rate, std::uint32_t &channels);
