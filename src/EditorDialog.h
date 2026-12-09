#pragma once
#include <QDialog>
#include <QSlider>
#include <QPushButton>

class EditorDialog : public QDialog
{
    Q_OBJECT

private:
    QSlider *brightness_slider = nullptr;
    QSlider *contrast_slider = nullptr;
    QPushButton *reset_button = nullptr;

private slots:
    void on_slider_changed();
    void on_reset_clicked();

signals:
    void settingsChanged(int brightness, int contrast);
    void resetRequested();

public:
    explicit EditorDialog(QWidget *parent = nullptr);
    void reset_sliders();
};
