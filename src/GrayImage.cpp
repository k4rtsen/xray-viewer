#include "GrayImage.h"
#include "ToneMapper.h"

void GrayImage::build_img(const XrayImage &xray_img, double low, double high)
{
    this->width = xray_img.get_width();
    this->height = xray_img.get_height();
    gray_pixels = to_gray(xray_img.get_pixels(), low, high);
}
