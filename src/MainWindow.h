#pragma once
#include <QMainWindow>

#include "XrayImage.h"

class QAction;

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    void create_menu();

    XrayImage xray_img;
    double low = {0.0}, high = {0.0};

    QAction *brightness_contrast_action = nullptr;

private slots:
    void open_file();
    void open_img_editor();

public:
    explicit MainWindow(QWidget *parent = nullptr);
};
