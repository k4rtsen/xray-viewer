#pragma once
#include <QMainWindow>

#include "XrayImage.h"
#include "GrayImage.h"
#include "ImageViewer.h"

class QAction;

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    double low = {0.0}, high = {0.0};

    XrayImage xray_img;
    GrayImage g_image;
    ImageViewer *viewer = nullptr;
    QAction *brightness_contrast_action = nullptr;

    void create_menu();

private slots:
    void open_file();
    void open_img_editor();
    void on_pixel_hovered(int x, int y);
    void on_pixel_left();

public:
    explicit MainWindow(QWidget *parent = nullptr);
};
