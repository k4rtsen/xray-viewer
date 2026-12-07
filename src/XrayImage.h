#pragma once

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

enum class LoadError
{
    success,
    open_error,
    wrong_size,
    read_error
};

class XrayImage
{
private:
    static constexpr std::size_t width = {512}, height = {1024}; // проверка с vector.size()
    uint32_t min_value = {0}, max_value = {0};
    std::vector<uint32_t> pixels; // преобразовываем данные из файла и храним исходные интенсивности

public:
    XrayImage() = default;
    std::size_t get_width() const { return width; }
    std::size_t get_height() const { return height; }
    uint32_t get_max_value() const { return max_value; }
    uint32_t get_min_value() const { return min_value; }
    const std::vector<uint32_t> &get_pixels() const { return pixels; }
    LoadError open_new_image(const std::string &);
    bool is_valid_image() const { return pixels.size() == width * height; }
    // return -1, если ошибка
    int64_t get_pixel(uint16_t, uint16_t) const;
    // Возвращает порог интенсивности, ниже которого находится заданный процент элементов
    int64_t get_percentile(double) const;
};
