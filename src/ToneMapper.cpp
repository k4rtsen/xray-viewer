#include "ToneMapper.h"
#include <cmath>

std::vector<uint8_t> to_gray(const std::vector<uint32_t> &original_intensity, double low, double high)
{
    constexpr uint8_t black = {0}, white = {255}, mid_gray = {128};
    // Одинаковые или не верные исходные данные, будет просто серая картинка
    if (low == high || low > high)
    {
        return std::vector<uint8_t>(original_intensity.size(), mid_gray);
    }

    std::vector<uint8_t> temp_gray_pxs;
    temp_gray_pxs.reserve(original_intensity.size());
    // На сколько нам нужно увеличить low, чтобы серый стал 1
    double step = (high - low) / white;

    for (auto val : original_intensity)
    {
        if (val <= low)
        {
            temp_gray_pxs.push_back(black);
        }
        else if (val >= high)
        {
            temp_gray_pxs.push_back(white);
        }
        else
        {
            // Сколько step помещается в диапазоне val - low, такое значение серого и ставим
            temp_gray_pxs.push_back(static_cast<uint8_t>(std::lround((val - low) / step)));
        }
    }

    return temp_gray_pxs;
}