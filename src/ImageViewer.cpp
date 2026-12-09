#include "ImageViewer.h"
#include <QPainter>
#include <QMouseEvent>
#include <QPointF>
#include <algorithm>
#include <cmath>

ImageViewer::ImageViewer(QWidget *parent) : QWidget(parent)
{
    setMouseTracking(true);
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

void ImageViewer::mouseMoveEvent(QMouseEvent *event)
{
    if (image.isNull())
    {
        return;
    }

    QPointF pos = event->position();
    if (target_rect.contains(pos))
    {
        // Расстояние от начала прямоугольника изображения
        const double dx = pos.x() - target_rect.left();
        const double dy = pos.y() - target_rect.top();

        // Находим на сколько сжалось изображение от исходных размеров
        const double scale_x = image.width() / target_rect.width();
        const double scale_y = image.height() / target_rect.height();

        // Вычисляем положение курсора в исходном изображении
        const int x = static_cast<int>(std::floor(dx * scale_x));
        const int y = static_cast<int>(std::floor(dy * scale_y));

        // Отсеиваем пограничные значения
        if (x < 0 || x >= image.width() ||
            y < 0 || y >= image.height())
        {
            emit pixel_left();
            return;
        }
        emit pixel_hovered(x, y);
    }
    else
    {
        emit pixel_left();
    }

    QWidget::mouseMoveEvent(event);
}

void ImageViewer::leaveEvent(QEvent *event)
{
    QWidget::leaveEvent(event);
    emit pixel_left();
}

void ImageViewer::set_image(const QImage &img)
{
    image = img;
    update();
}
