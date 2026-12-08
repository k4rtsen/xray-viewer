#pragma once
#include <QWidget>
#include <QImage>
#include <QRectF>
#include <QPaintEvent>

class ImageViewer : public QWidget
{
    Q_OBJECT
private:
    QImage image;
    QRectF target_rect;

protected:
    void paintEvent(QPaintEvent *event) override;

public:
    explicit ImageViewer(QWidget *parent = nullptr);
    void set_image(const QImage &img);
};