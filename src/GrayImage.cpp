#include "GrayImage.h"
#include "ToneMapper.h"

int16_t GrayImage::get_pixel(uint16_t x, uint16_t y) const
{
    if (!this->is_valid())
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
    return gray_pixels.at(y * static_cast<int>(width) + x);
}

void GrayImage::build_img(const XrayImage &xray_img, double low, double high)
{
    this->width = xray_img.get_width();
    this->height = xray_img.get_height();
    gray_pixels = to_gray(xray_img.get_pixels(), low, high);
}
