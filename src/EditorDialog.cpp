#include "EditorDialog.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QSignalBlocker>

EditorDialog::EditorDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Brightness / Contrast");

    brightness_slider = new QSlider(Qt::Horizontal, this);
    brightness_slider->setRange(-100, 100);
    brightness_slider->setValue(0);
    connect(brightness_slider, &QSlider::valueChanged, this, &EditorDialog::on_slider_changed);

    contrast_slider = new QSlider(Qt::Horizontal, this);
    contrast_slider->setRange(-100, 100);
    contrast_slider->setValue(0);
    connect(contrast_slider, &QSlider::valueChanged, this, &EditorDialog::on_slider_changed);

    reset_button = new QPushButton("Reset", this);
    connect(reset_button, &QPushButton::clicked, this, &EditorDialog::on_reset_clicked);

    QHBoxLayout *brightness_row = new QHBoxLayout;
    brightness_row->addWidget(new QLabel("Brightness", this));
    brightness_row->addWidget(brightness_slider);

    QHBoxLayout *contrast_row = new QHBoxLayout;
    contrast_row->addWidget(new QLabel("Contrast", this));
    contrast_row->addWidget(contrast_slider);

    QHBoxLayout *btn_row = new QHBoxLayout;
    btn_row->addStretch();
    btn_row->addWidget(reset_button);
    btn_row->addStretch();

    QVBoxLayout *main_box = new QVBoxLayout(this);
    main_box->addLayout(brightness_row);
    main_box->addLayout(contrast_row);
    main_box->addLayout(btn_row);
}

void EditorDialog::reset_sliders()
{
    const QSignalBlocker block_b(brightness_slider);
    const QSignalBlocker block_c(contrast_slider);
    brightness_slider->setValue(0);
    contrast_slider->setValue(0);
}

void EditorDialog::on_slider_changed()
{
    emit settingsChanged(brightness_slider->value(), contrast_slider->value());
}

void EditorDialog::on_reset_clicked()
{
    reset_sliders();
    emit resetRequested();
}