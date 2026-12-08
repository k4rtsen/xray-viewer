#include <QAction>
#include <QFileDialog>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QString>
#include <QStatusBar>

#include "MainWindow.h"
#include "QtBridge.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("X-Ray Viewer");
    setWindowState(Qt::WindowMaximized);
    create_menu();

    viewer = new ImageViewer(this);
    setCentralWidget(viewer);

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
    this->low = static_cast<double>(temp_low);
    this->high = static_cast<double>(temp_high);
    // Здесь у нас уже есть: класс, хранящий исходные интенсивности; нижняя и верхняя границы отсечения

    // Переводим исходные пиксели в шкалу [0-255], где 0 - черный, 255 - белый
    g_image.build_img(xray_img, low, high);
    // Форматируем полученные данные в объект QImage
    QImage img = to_qimage(g_image);
    if (img.isNull())
    {
        QMessageBox::critical(this, "Error pixels load", "The conversion of pixels into a coherent image has broken.");
        return;
    }

    // Если все хорошо построилось:
    // - активируем пункт меню изменения изображения
    this->brightness_contrast_action->setEnabled(true);
    //  - выводим изображение
    viewer->set_image(img);
    connect(viewer, &ImageViewer::pixel_hovered, this, &MainWindow::on_pixel_hovered);
    connect(viewer, &ImageViewer::pixel_left, this, &MainWindow::on_pixel_left);
}

void MainWindow::open_img_editor()
{
    // TODO: открыть новое окно с ползунками для настроек изображения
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
