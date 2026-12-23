#include <QtWidgets>
#include "ADNS3080.hpp"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("ADNS-3080 Viewer");
    //window.resize(800, 600);

    QTabWidget tab(&window);
    QVBoxLayout windowLayout(&window);
    windowLayout.addWidget(&tab);
    windowLayout.setSizeConstraint(QLayout::SetFixedSize);
    QWidget tab1, tab2;
    tab.addTab(&tab1, "Live Feed");
    tab.addTab(&tab2, "Tab 2");

    // Tab 1
    QLabel label;
    QLabel imageLabel;
    QPushButton button("Button");
    QPixmap image(ASSET_DIR "/standby.jpeg");

    imageLabel.setPixmap(
        image.scaled(
            400, 400,
            Qt::KeepAspectRatio,
            Qt::FastTransformation
        )
    );
    imageLabel.setAlignment(Qt::AlignCenter);

    QVBoxLayout verticalLayout(&tab1);
    verticalLayout.addWidget(&imageLabel);
    verticalLayout.addWidget(&label);
    verticalLayout.addWidget(&button);

    // Tab 2
    QVBoxLayout topLayout(&tab2);
    QSlider slider(Qt::Horizontal);
    QSpinBox spin;

    slider.setRange(0, 100);
    spin.setReadOnly(true);

    QHBoxLayout horizontalLayout;
    horizontalLayout.addWidget(&slider);
    horizontalLayout.addWidget(&spin);

    topLayout.addLayout(&horizontalLayout);

    QObject::connect(&slider, &QAbstractSlider::valueChanged, &spin, &QSpinBox::setValue);
    slider.setValue(40);

    // Sensor
    ADNS3080 sensor;
    QObject::connect(&sensor, &ADNS3080::frameReady, &imageLabel, [&](const QImage &img) {
        imageLabel.setPixmap(QPixmap::fromImage(img));
        label.setText("Theta: " + QString::number(sensor.theta, 'f', 2));
    });

    // Try to open the serial port every second until it works
    QTimer retry;
    QObject::connect(&retry, &QTimer::timeout, [&]() {
        if (sensor.start_serial())
            retry.stop();
    });
    retry.start(1000);

    window.show();

    return app.exec();
}