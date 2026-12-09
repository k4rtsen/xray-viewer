#pragma once
#include <QMainWindow>

#include "XrayImage.h"
#include "GrayImage.h"
#include "ImageViewer.h"
#include "EditorDialog.h"

class QAction;

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    // Яркость: сдвигаем окно [low, high] влево/вправо
    // Контрастность: сужаем/расширяем окно [low, high]
    double base_low = {0.0}, base_high = {0.0}; // Сохраняем лишь при загрузке файла и больше не меняем
    double low = {0.0}, high = {0.0};           // Меняются при изменении яркости или контрастности

    XrayImage xray_img;
    GrayImage g_image;
    ImageViewer *viewer = nullptr;
    EditorDialog *editor_dialog = nullptr;
    QAction *brightness_contrast_action = nullptr;

    void create_menu();
    void update_image();

private slots:
    void open_file();
    void open_img_editor();
    void on_pixel_hovered(int x, int y);
    void on_pixel_left();
    void on_editor_settings_changed(int brightness, int contrast);
    void on_editor_reset();

public:
    explicit MainWindow(QWidget *parent = nullptr);
};
