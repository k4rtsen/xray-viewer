#pragma once

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

class XrayImage
{
private:
    static constexpr std::size_t width = {512}, height = {1024};
    uint32_t min_value = {0}, max_value = {0};
    std::vector<uint32_t> pixels;

public:
    XrayImage() = default;
    std::size_t get_width() const { return width; }
    std::size_t get_height() const { return height; }
    uint32_t get_max_value() const { return max_value; }
    uint32_t get_min_value() const { return min_value; }
    // TODO: вернуть enum class с результатом загрузки: файл не открылся (не
    // верный путь или не существует файла), неверный размер, ошибка чтения, успех 
    bool open_new_image(const std::string &);
    bool is_valid_image() const;
    // return -1, если ошибка
    int64_t get_pixel(uint16_t, uint16_t) const;
    uint32_t get_percentile(double) const;
};
