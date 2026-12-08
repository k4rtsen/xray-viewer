#include "ImageViewer.h"
#include <QPainter>
#include <algorithm>

ImageViewer::ImageViewer(QWidget *parent) : QWidget(parent)
{
}

void ImageViewer::paintEvent(QPaintEvent *)
{
    if (image.isNull())
    {
        return;
    }

    const double widget_w = width();
    const double widget_h = height();
    const double image_w = image.width();
    const double image_h = image.height();

    // Находим какое соотношение будет иметь рисуемая картинка
    double scale = std::min((widget_w / image_w), (widget_h / image_h));
    // Вычисляем размер картинки на экране
    double draw_w = image_w * scale;
    double draw_h = image_h * scale;
    // Отступы слева, справа и сверху, снизу
    double left = (widget_w - draw_w) / 2;
    double top = (widget_h - draw_h) / 2;

    target_rect = QRectF(left, top, draw_w, draw_h);

    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    painter.drawImage(target_rect, image);
}

void ImageViewer::set_image(const QImage &img)
{
    image = img;
    update();
}
