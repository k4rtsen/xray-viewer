// #include <QApplication>
// #include <QMainWindow>
#include <iostream>
#include "XrayImage.h"
#include "GrayImage.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Please, enter the file name. For example: ./xray-viewer data_0.raw\n";
        return 1;
    }

    // QApplication app(argc, argv);

    // QMainWindow window;
    // window.setWindowTitle("X-Ray Viewer");
    // window.resize(800, 600);
    // window.show();

    XrayImage xrayimg;
    auto err = xrayimg.open_new_image(argv[1]);
    if (err != LoadError::success)
    {
        std::cerr << "Failed to open image, error code: " << static_cast<int>(err) << '\n';
        return 1;
    }

    GrayImage g_img;
    if (xrayimg.is_valid_image())
    {
        const double low_p = {0.5}, high_p = {99.5};
        int64_t low = xrayimg.get_percentile(low_p);
        int64_t high = xrayimg.get_percentile(high_p);
        if (low >= 0 && high >= 0)
        {
            g_img.build_img(xrayimg, static_cast<double>(low), static_cast<double>(high));

            std::cout << "Is valid gray picture? " << g_img.is_valid() << '\n';
        }
        else
        {
            std::cerr << "Borders is not valid...\n";
        }
    }
    else
    {
        std::cerr << "Image is not valid...\n";
    }

    return 0; // app.exec();
}