#include <QDebug>
#include <QThread>

#include "EditorWorker.h"
#include "GrayImage.h"
#include "QtBridge.h"

EditorWorker::EditorWorker(QObject *parent) : QObject(parent)
{
}

void EditorWorker::render(std::shared_ptr<const XrayImage> xray_img,
                          double low,
                          double high,
                          quint64 generation)
{
    if (!xray_img || !xray_img->is_valid_image())
    {
        emit rendered(QImage(), generation);
        return;
    }

    GrayImage gray;
    gray.build_img(*xray_img, low, high);
    QImage q_img = to_qimage(gray);
    emit rendered(q_img, generation);
}