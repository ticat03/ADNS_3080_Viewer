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
    tab.addTab(&tab2, "Pattern Extraction");

    // Tab 1 - Live Feed
    QLabel labelThetaTab1("Theta: ");
    QLabel labelFPS("FPS: ");
    QLabel ImgLabel;
    QPixmap image(ASSET_DIR "/standby.jpeg");

    ImgLabel.setPixmap(
        image.scaled(
            400, 400,
            Qt::KeepAspectRatio,
            Qt::FastTransformation
        )
    );
    ImgLabel.setAlignment(Qt::AlignCenter);

    // Main Layout - Left: Feed, Right: Values
    QHBoxLayout HLayoutTab1(&tab1);
    HLayoutTab1.addWidget(&ImgLabel);

    // Values Layout
    QVBoxLayout VLayoutTab1;
    VLayoutTab1.addWidget(&labelThetaTab1);
    VLayoutTab1.addWidget(&labelFPS);
    HLayoutTab1.addLayout(&VLayoutTab1);

    // Tab 2 - Pattern Extraction
    QLabel labelThetaTab2("Theta: ");
    QLabel labelX("X: ");
    QLabel labelY("Y: ");
    QLabel rotImgLabel;
    QLabel TorusLabel;

    // Main Layout - Left: Rotated Feed + gradients and result, Right: DeBruijn Torus
    QHBoxLayout HLayoutTab2(&tab2);
    
    // Rotated Live Feed Layout
    QVBoxLayout VLayoutTab2;
    VLayoutTab2.addWidget(&labelThetaTab2);
    
    QHBoxLayout HLayout2Tab2;
    HLayout2Tab2.addWidget(&labelX);
    HLayout2Tab2.addWidget(&labelY);
    VLayoutTab2.addLayout(&HLayout2Tab2);

    HLayoutTab2.addLayout(&VLayoutTab2);

    HLayoutTab2.addWidget(&TorusLabel);

    // Sensor
    ADNS3080 sensor;
    QObject::connect(&sensor, &ADNS3080::frameReady, &ImgLabel, [&](const QImage &img) {
        ImgLabel.setPixmap(QPixmap::fromImage(img));
        labelThetaTab1.setText("Theta: " + QString::number(sensor.theta, 'f', 2));
        labelThetaTab2.setText("Theta: " + QString::number(sensor.theta, 'f', 2));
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