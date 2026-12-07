#pragma once

#include <cstdint>
#include <vector>

std::vector<uint8_t> to_gray(const std::vector<uint32_t> &original_intensity, double low, double high);