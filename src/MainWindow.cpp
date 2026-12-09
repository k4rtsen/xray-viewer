#include <QAction>
#include <QFileDialog>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QString>
#include <QStatusBar>

#include <cmath>
#include <algorithm>
#include "MainWindow.h"
#include "QtBridge.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("X-Ray Viewer");
    setWindowState(Qt::WindowMaximized);
    create_menu();

    viewer = new ImageViewer(this);
    setCentralWidget(viewer);
    connect(viewer, &ImageViewer::pixel_hovered, this, &MainWindow::on_pixel_hovered);
    connect(viewer, &ImageViewer::pixel_left, this, &MainWindow::on_pixel_left);

    statusBar()->show();
}

void MainWindow::create_menu()
{
    QMenu *file_menu = menuBar()->addMenu("File");

    QAction *open_action = file_menu->addAction("Open");
    connect(open_action, &QAction::triggered, this, &MainWindow::open_file);

    file_menu->addSeparator();

    brightness_contrast_action = file_menu->addAction("Brightness/contrast");
    brightness_contrast_action->setEnabled(false);
    connect(brightness_contrast_action, &QAction::triggered, this, &MainWindow::open_img_editor);

    file_menu->addSeparator();

    QAction *quit_action = file_menu->addAction("Quit");
    connect(quit_action, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::open_file()
{
    constexpr double low_percent = {0.5}, high_percent = {99.5};

    const QString file_path = QFileDialog::getOpenFileName(
        this, "Open X-ray image", QString(), "RAW images (*.raw);;All files (*)");
    if (file_path.isEmpty()) // «Отмена»
    {
        return;
    }

    // Пытаемся прочитать файл, указанный выше
    const LoadError err = xray_img.open_new_image(file_path.toStdString());
    switch (err)
    {
    case LoadError::success:
        break;
    case LoadError::open_error:
        QMessageBox::warning(this, "Cannot open file",
                             "The file could not be opened. Check the path and permissions.");
        return;
    case LoadError::wrong_size:
        QMessageBox::warning(this, "Incorrect file size",
                             "The file size should be exactly 2,097,152 bytes.");
        return;
    case LoadError::read_error:
        QMessageBox::warning(this, "File reading error",
                             "The specified file cannot be read; please check the data integrity.");
        return;
    }

    // Если нет никаких ошибок, значит исходный вектор интенсивностей заполнен и можем дальше работать с ними
    // Находим верхнюю и нижнюю границу отсечения
    int64_t temp_low = xray_img.get_percentile(low_percent);
    int64_t temp_high = xray_img.get_percentile(high_percent);
    // Если указаны некорректные проценты отсечения, обрываем вывод изображения
    // Эту ошибку можно исправлять только программно, т.к. проценты зашиты в переменных low_percent, high_percent
    if (temp_low < 0 || temp_high < 0)
    {
        QMessageBox::critical(this, "Borders is not valid...", "Check the cutoff boundaries that were specified.");
        return;
    }
    base_low = static_cast<double>(temp_low);
    low = base_low;
    base_high = static_cast<double>(temp_high);
    high = base_high;
    // Здесь у нас уже есть: класс, хранящий исходные интенсивности; нижняя и верхняя границы отсечения

    // Если все хорошо построилось:
    // - cобираем и выводим изображение
    update_image();
    // - активируем пункт меню изменения изображения
    this->brightness_contrast_action->setEnabled(true);
    if (editor_dialog)
    {
        editor_dialog->reset_sliders();
    }
}

void MainWindow::open_img_editor()
{
    if (!editor_dialog)
    {
        editor_dialog = new EditorDialog(this);
        connect(editor_dialog, &EditorDialog::settingsChanged, this, &MainWindow::on_editor_settings_changed);
        connect(editor_dialog, &EditorDialog::resetRequested, this, &MainWindow::on_editor_reset);
    }

    editor_dialog->show();
    editor_dialog->raise();
    editor_dialog->activateWindow();
}

void MainWindow::on_pixel_hovered(int x, int y)
{
    int64_t px_intensity = xray_img.get_pixel(static_cast<uint16_t>(x), static_cast<uint16_t>(y));
    if (px_intensity < 0)
    {
        return;
    }
    QString text{"x = " + QString::number(x) +
                 "\ty = " + QString::number(y) +
                 "\t|\tintensity = " + QString::number(px_intensity)};
    statusBar()->showMessage(text);
}

void MainWindow::on_pixel_left()
{
    statusBar()->clearMessage();
}

void MainWindow::on_editor_settings_changed(int brightness, int contrast)
{
    // Ширина
    const double span = base_high - base_low;
    if (span <= 0)
    {
        low = base_low;
        high = base_high;
        update_image();
        return;
    }

    const double center = 0.5 * (base_low + base_high);
    const double half_span = 0.5 * span;

    const double shift = (static_cast<double>(brightness) / 100.0) * span;
    const double new_center = center - shift;

    const double scale = std::pow(4.0, -static_cast<double>(contrast) / 100);
    const double new_half_span = std::max(1.0, half_span * scale);

    double cur_low = new_center - new_half_span;
    double cur_high = new_center + new_half_span;

    low = cur_low;
    high = cur_high;

    update_image();
}

void MainWindow::on_editor_reset()
{
    low = base_low;
    high = base_high;
    update_image();
}

void MainWindow::update_image()
{
    // Переводим исходные пиксели в шкалу [0-255], где 0 - черный, 255 - белый
    g_image.build_img(xray_img, low, high);
    // Переносим полученные данные в объект QImage
    QImage img = to_qimage(g_image);
    if (img.isNull())
    {
        QMessageBox::critical(this, "Error pixels load", "The conversion of pixels into a coherent image has broken.");
        return;
    }
    //  - выводим изображение
    viewer->set_image(img);
}