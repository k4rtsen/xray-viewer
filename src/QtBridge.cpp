#include "QtBridge.h"
#include <cstring>
#include <algorithm>

QImage to_qimage(const GrayImage &gray)
{
    if (!gray.is_valid())
    {
        return QImage();
    }

    int w = static_cast<int>(gray.get_width());
    int h = static_cast<int>(gray.get_height());

    QImage result(w, h, QImage::Format_Grayscale8);

    for (int i = 0; i < result.height(); ++i)
    {
        const uint8_t *gray_row = gray.get_pixels().data() + w * i; // откуда
        uchar *line = result.scanLine(i);                           // куда
        std::copy_n(gray_row, w, line);                             // копирование построчно
    }
    return result;
}
