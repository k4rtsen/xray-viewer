#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>
#include "XrayImage.h"

class GrayImage
{
private:
    std::size_t width = {0}, height = {0};
    std::vector<uint8_t> gray_pixels;

public:
    GrayImage() = default;
    const std::vector<uint8_t> &get_pixels() const { return gray_pixels; }
    int16_t get_pixel(uint16_t x, uint16_t y) const;
    size_t get_width() const { return width; }
    size_t get_height() const { return height; }
    // Отсекает пустой/битый объект
    // Может быть так, что вектор еще не заполнен и size = 0 == width{0} + height{0} вернуть true
    bool is_valid() const { return !gray_pixels.empty() && (gray_pixels.size() == (width * height)); }
    void build_img(const XrayImage &, double, double);
};
