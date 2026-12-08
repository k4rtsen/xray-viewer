#include "QtBridge.h"
#include <cstring>

QImage to_qimage(const GrayImage &gray)
{
    if (!gray.is_valid())
    {
        return QImage();
    }

    QImage result(static_cast<int>(gray.get_width()), static_cast<int>(gray.get_height()), QImage::Format_Grayscale8);
    for (int y = 0; y < result.height(); ++y)
    {
        uchar *line = result.scanLine(y);
        for (int x = 0; x < result.width(); ++x)
        {
            int16_t px = gray.get_pixel(static_cast<uint16_t>(x), static_cast<uint16_t>(y));
            if (px < 0)
            {
                return QImage();
            }
            line[x] = static_cast<uchar>(px);
        }
    }
    return result;
}
