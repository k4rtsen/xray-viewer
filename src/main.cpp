#include <QApplication>
#include <QMainWindow>
#include "XrayImage.h"
#include <iostream>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Please, enter the file name. For example: ./xray-viewer data_0.raw\n";
        return 1;
    }

    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("X-Ray Viewer");
    window.resize(800, 600);
    window.show();

    XrayImage xrayimg;
    auto err = xrayimg.open_new_image(argv[1]);
    if (err != LoadError::success)
    {
        std::cerr << "Failed to open image, error code: " << static_cast<int>(err) << '\n';
    }

    if (xrayimg.is_valid_image())
        std::cout << "px 0,0:\t\t" << xrayimg.get_pixel(0, 0) << '\n'
                  << "px 511,1023:\t" << xrayimg.get_pixel(511, 1023) << '\n'
                  << "px 512,0:\t" << xrayimg.get_pixel(512, 0) << '\n'
                  << "px 0,1024:\t" << xrayimg.get_pixel(0, 1024) << '\n'
                  << "Min:\t\t" << xrayimg.get_min_value() << '\n'
                  << "Max:\t\t" << xrayimg.get_max_value() << '\n'
                  << "-12.5%:\t\t" << xrayimg.get_percentile(-12.5) << '\n'
                  << "0%:\t\t" << xrayimg.get_percentile(0) << '\n'
                  << "0.5%:\t\t" << xrayimg.get_percentile(0.5) << '\n'
                  << "99.5%:\t\t" << xrayimg.get_percentile(99.5) << '\n'
                  << "100%:\t\t" << xrayimg.get_percentile(100) << '\n'
                  << "122%:\t\t" << xrayimg.get_percentile(122) << '\n';
    else
        std::cerr << "Image is not valid...\n";

    return app.exec();
}