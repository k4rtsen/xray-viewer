#pragma once
#include <memory>
#include <QObject>
#include <QImage>
#include "XrayImage.h"

class EditorWorker : public QObject
{
    Q_OBJECT

private:

public slots:
    void render(std::shared_ptr<const XrayImage> xray_img,
                double low,
                double high,
                quint64 generation);

signals:
    void rendered(const QImage &image, quint64 generation);

public:
    explicit EditorWorker(QObject *parent = nullptr);
};