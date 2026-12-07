#include <QAction>
#include <QFileDialog>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QString>
#include <iostream>

#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("X-Ray Viewer");
    setWindowState(Qt::WindowMaximized);
    create_menu();
}

void MainWindow::create_menu()
{
    QMenu *file_menu = menuBar()->addMenu("File");

    QAction *open_action = file_menu->addAction("Open...");
    connect(open_action, &QAction::triggered, this, &MainWindow::open_file);

    file_menu->addSeparator();

    brightness_contrast_action = file_menu->addAction("Brightness/contrast...");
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

    // Пытаемся открыть по пути, указанный выше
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

    // Если нет никких ошибок, значит исходный вектор интенсивностей заполнен и можем дольше работать с ними
    // Находим верхнюю и нижнюю границу отсечения
    int64_t temp_low = xray_img.get_percentile(low_percent);
    int64_t temp_high = xray_img.get_percentile(high_percent);
    // Если указаны некорректные проценты отсечения, обрываем вывод изображения
    // Эту ошибку исправлять только программно, т.к. проценты зашиты в переменных low_percent, high_percent
    if (temp_low < 0 || temp_high < 0)
    {
        QMessageBox::critical(this, "Borders is not valid...", "Check the cutoff boundaries that were specified.");
        return;
    }

    this->low = static_cast<double>(temp_low);
    this->high = static_cast<double>(temp_high);
    this->brightness_contrast_action->setEnabled(true);

    std::cout << "Low border: " << low << '\n'
              << "High border: " << high << '\n'
              << "File path: " << file_path.toStdString() << '\n';
}

void MainWindow::open_img_editor()
{
    // TODO: открыть новое окно с ползунками для настроек изображения
}