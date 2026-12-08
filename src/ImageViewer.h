#pragma once
#include <QWidget>
#include <QImage>
#include <QRectF>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QEvent>

class ImageViewer : public QWidget
{
    Q_OBJECT
private:
    QImage image;
    QRectF target_rect;

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

signals:
    void pixel_hovered(int x, int y);
    void pixel_left();

public:
    explicit ImageViewer(QWidget *parent = nullptr);
    void set_image(const QImage &img);
};