#pragma once
#include <QMainWindow>
#include <QThread>
#include <QAction>
#include <memory>

#include "XrayImage.h"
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

    // TODO: свежая очередь. Запускать поток только тогда, когда предыдущий закончился.
    // Если есть очередь из данных мы передаем в поток самые свежие
    // данные, а не просчитываем по очереди все, что пришло
    bool render_busy = {false};
    bool pending_render = {false};
    double pending_low = {0.0};
    double pending_high = {0.0};
    quint64 pending_gen = {0};

    // счетчик открывающихся файлов, нужен, чтобы пришедший результат старого снимка не изменил новый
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
