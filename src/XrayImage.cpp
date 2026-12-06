#include <cstdint>
#include <cstddef>
#include <fstream>
#include <utility>
#include <vector>
#include <algorithm>
#include <cmath>
#include "XrayImage.h"

using std::move,
    std::sort,
    std::lround,
    std::vector,
    std::ifstream,
    std::ios;

LoadError XrayImage::open_new_image(const std::string &file_path)
{
    constexpr std::size_t pixel_in_bytes = {4};
    constexpr std::size_t byte_size = {8};
    constexpr std::size_t file_size = {width * height * pixel_in_bytes};
    vector<uint32_t> temp_pixels;

    ifstream file(file_path, ios::binary);
    if (!file)
    {
        return LoadError::open_error;
    }

    // Находим размер файла, если не совпал, выдаем ошибку размера файла
    file.clear();
    file.seekg(0, ios::end);
    auto size = file.tellg();
    if (size == -1)
    {
        return LoadError::read_error;
    }
    if (static_cast<size_t>(size) != file_size)
    {
        return LoadError::wrong_size;
    }
    // Возвращаемся в начало файла
    file.clear();
    file.seekg(0, ios::beg);

    temp_pixels.reserve(width * height);

    // Цикл для чтения побайтово и записи значений пикселей, min, max
    uint32_t min{UINT32_MAX}, max{0};
    for (std::size_t i = 0; i < width * height; ++i)
    {
        // pixel = b0 + b1*256 + b2*256^2 + b3*256^3 (little-endian по условию ТЗ)
        // по данным из тестовых файлов последний (4-й) байт всегда будет 0
        uint32_t pixel = {0};
        // Для одного пикселя читаем 4 байта (по условию ТЗ)
        for (uint8_t byte = 0; byte < pixel_in_bytes; ++byte)
        {
            int cur_byte = file.get();
            if (file.bad() || cur_byte < 0)
            {
                return LoadError::read_error;
            }
            pixel += (static_cast<uint32_t>(cur_byte) << (byte_size * byte));
        }
        // Пока записываем во временные переменные, чтобы не испортить члены класса
        if (pixel < min)
        {
            min = pixel;
        }
        if (pixel > max)
        {
            max = pixel;
        }

        temp_pixels.push_back(pixel);
    }
    // Переносим данные в члены класса, т.к. ничего не сломалось выше
    min_value = min;
    max_value = max;
    pixels = move(temp_pixels);

    return LoadError::success;
}

int64_t XrayImage::get_pixel(uint16_t x, uint16_t y) const
{
    if (!this->is_valid_image())
    {
        return -1;
    }
    if (x > width - 1)
    {
        return -1;
    }
    if (y > height - 1)
    {
        return -1;
    }
    return pixels.at(y * width + x);
}

int64_t XrayImage::get_percentile(double percent) const
{
    if (!this->is_valid_image())
    {
        return -1;
    }
    if (percent < 0 || percent > 100)
    {
        return -1;
    }

    vector<uint32_t> pixels_copy{pixels};
    sort(pixels_copy.begin(), pixels_copy.end());

    return pixels_copy.at(lround(static_cast<double>(pixels_copy.size() - 1) / 100.0 * percent));
}
