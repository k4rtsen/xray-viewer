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
    // Курсор на изображении, вызывается on_pixel_hovered
    connect(viewer, &ImageViewer::pixel_hovered, this,
            &MainWindow::on_pixel_hovered);
    // Курсор покинул изображение, вызывается on_pixel_left
    connect(viewer, &ImageViewer::pixel_left, this,
            &MainWindow::on_pixel_left);

    worker = new EditorWorker(nullptr);
    // Все методы worker, выполняется в потоке render_thread
    worker->moveToThread(&render_thread);
    // emit render_requested у нас вызывается только в request_render
    connect(this, &MainWindow::render_requested,
            worker, &EditorWorker::render);
    // Когда закончена работа у работника, он возвращает результат в on_rendered
    connect(worker, &EditorWorker::rendered,
            this, &MainWindow::on_rendered);
    // Как только поток закончит свою работу, мы удаляем работника
    connect(&render_thread, &QThread::finished,
            worker, &QObject::deleteLater);
    render_thread.start();

    statusBar()->show();
}

MainWindow::~MainWindow()
{
    render_thread.quit(); // говорит фоновому потоку: заверши цикл событий потока, как только освободишься
    render_thread.wait(); // говорит главному потоку: подожди, пока фоновый поток завершит свою работу
}

void MainWindow::create_menu()
{
    QMenu *file_menu = menuBar()->addMenu("File");

    QAction *open_action = file_menu->addAction("Open");
    connect(open_action, &QAction::triggered, this,
            &MainWindow::open_file);

    file_menu->addSeparator();

    brightness_contrast_action = file_menu->addAction("Brightness/contrast");
    brightness_contrast_action->setEnabled(false);
    connect(brightness_contrast_action, &QAction::triggered,
            this, &MainWindow::open_img_editor);

    file_menu->addSeparator();

    QAction *quit_action = file_menu->addAction("Quit");
    connect(quit_action, &QAction::triggered,
            this, &QWidget::close);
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
    XrayImage loaded_img;
    const LoadError err = loaded_img.open_new_image(file_path.toStdString());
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
    double temp_low = static_cast<double>(loaded_img.get_percentile(low_percent));
    double temp_high = static_cast<double>(loaded_img.get_percentile(high_percent));
    // Если указаны некорректные проценты отсечения или произошла другая ошибка (вернулось -1), обрываем вывод изображения
    if (temp_low < 0 || temp_high < 0)
    {
        QMessageBox::critical(this, "Invalid cutoff bounds...", "Check the cutoff boundaries that were specified.");
        return;
    }

    // Строим картинку из локальных данных
    GrayImage g_image;
    // Переводим исходные пиксели в шкалу [0-255], где 0 - черный, 255 - белый
    if (loaded_img.is_valid_image())
    {
        g_image.build_img(loaded_img, temp_low, temp_high);
    }
    // Переносим полученные данные в объект QImage
    QImage img = to_qimage(g_image);
    if (img.isNull())
    {
        QMessageBox::critical(this, "Image conversion error", "Failed to convert pixels into an image.");
        return;
    }

    // Если все хорошо построилось:
    // - переносим локальные данные в класс
    low = temp_low;
    high = temp_high;
    base_low = low;
    base_high = high;
    xray_image = std::make_shared<const XrayImage>(std::move(loaded_img));
    // обновляем генерацию (какой по счету файл пришел)
    ++generation;
    // если у старого файла была очередь, она не актуальна, сбрасываем
    pending_render = false;
    //  - выводим изображение
    viewer->set_image(img);
    // - активируем пункт меню изменения изображения
    this->brightness_contrast_action->setEnabled(true);
    // - сбрасываем предыдущие значения слайдеров, если они есть
    if (editor_dialog)
    {
        editor_dialog->reset_sliders();
    }
}

void MainWindow::open_img_editor()
{
    // Создаем окно диалога один раз, при первом выборе пункта меню
    if (!editor_dialog)
    {
        editor_dialog = new EditorDialog(this);
        // если в editor_dialog меняются ползунки, вызывается on_editor_settings_changed
        connect(editor_dialog, &EditorDialog::settingsChanged,
                this, &MainWindow::on_editor_settings_changed);
        // если нажимается кнопка сброса, вызывается on_editor_reset
        connect(editor_dialog, &EditorDialog::resetRequested,
                this, &MainWindow::on_editor_reset);
    }
    // Заново окно editor не создаем, а просто скрываем и раскрываем
    editor_dialog->show();
    editor_dialog->raise();
    editor_dialog->activateWindow();
}

void MainWindow::on_pixel_hovered(int x, int y)
{
    if (!xray_image || !xray_image->is_valid_image())
    {
        return;
    }
    int64_t px_intensity = xray_image->get_pixel(static_cast<uint16_t>(x), static_cast<uint16_t>(y));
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
    // Центр
    const double center = 0.5 * (base_low + base_high);
    // Половина ширины
    const double half_span = 0.5 * span;

    // При максимальной яркости high = base_low, а при
    // минимальной наоборот low = base_high, причем и low, и high
    // двигаются в одну сторону и на одинаковое расстояние

    // Сдвиг до полной ширины влево или вправо, пропорционально яркости
    const double shift = (static_cast<double>(brightness) / 100.0) * span;
    // Считаем где будет новый центр
    const double new_center = center - shift;

    // При максимальной контрастности окно [low, high] сужается в 4 раза,
    // а при минимальной расширяется в 4 раза

    // Насколько должно расшириться/сузиться
    const double scale = std::pow(4.0, -static_cast<double>(contrast) / 100);
    // Сколько должно отойти от текущего центра (если была изменена яркость, то центр высчитывается на предыдущем этапе)
    const double new_half_span = std::max(1.0, half_span * scale);

    // Собираем текущие показатели границ
    double cur_low = new_center - new_half_span;
    double cur_high = new_center + new_half_span;

    // Передаем в члены класса (!не базовые, которые считаются вначале и больше не меняются!)
    low = cur_low;
    high = cur_high;
    request_render();
}

void MainWindow::on_editor_reset()
{
    low = base_low;
    high = base_high;
    request_render();
}

void MainWindow::on_rendered(const QImage &image, quint64 gen)
{
    // Как только работник завершает свою работу, сбрасываем его занятость
    render_busy = false;
    // Показываем, только если ответ относится к текущему файлу и картинка не пустая
    if (gen == generation && !image.isNull())
    {
        viewer->set_image(image);
    }
    // Если есть отложенное изменение, сбрасываем флаг и заново запускаем рендеринг
    if (pending_render)
    {
        pending_render = false;
        request_render();
    }
}

void MainWindow::request_render()
{
    if (!xray_image || !xray_image->is_valid_image())
    {
        return;
    }
    // Если пришло какое-то изменение от слайдеров или кнопки,
    // и рендер пока выполняет свою работу, то есть неотправленные изменения
    if (render_busy)
    {
        pending_render = true;
        return;
    }

    // Устанавливаем, что работник начал свою работу
    render_busy = true;
    // И запускаем его
    emit render_requested(xray_image, low, high, generation);
}
