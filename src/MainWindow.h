#pragma once
#include <memory>
#include <QMainWindow>
#include <QThread>
#include <QAction>

#include "XrayImage.h"
#include "GrayImage.h"
#include "ImageViewer.h"
#include "EditorDialog.h"
#include "EditorWorker.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    // Яркость: сдвигаем окно [low, high] влево/вправо
    // Контрастность: сужаем/расширяем окно [low, high]
    double base_low = {0.0}, base_high = {0.0}; // Сохраняем лишь при загрузке файла и больше не меняем
    double low = {0.0}, high = {0.0};           // Меняются при изменении яркости или контрастности

    std::shared_ptr<const XrayImage> xray_image = nullptr;
    ImageViewer *viewer = nullptr;
    EditorDialog *editor_dialog = nullptr;
    QAction *brightness_contrast_action = nullptr;

    quint64 generation = {0};
    EditorWorker *worker = nullptr;
    QThread render_thread;

    void create_menu();

private slots:
    void open_file();
    void open_img_editor();
    void on_pixel_hovered(int x, int y);
    void on_pixel_left();
    void on_editor_settings_changed(int brightness, int contrast);
    void on_editor_reset();
    void on_rendered(const QImage &image, quint64 gen);

signals:
    void render_requested(std::shared_ptr<const XrayImage> img,
                          double low,
                          double high,
                          quint64 generation);

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};
