#ifndef ADNS3080_HPP
#define ADNS3080_HPP

#include <libserialport.h>
#include <QtWidgets>

#define IMG_LEN 30

class ADNS3080 : public QObject {
    Q_OBJECT
public:
    explicit ADNS3080(QObject *parent = nullptr);
    ~ADNS3080();
    bool start_serial();
    void wait_start_msg();
    uint8_t frame[IMG_LEN][IMG_LEN];
    float theta = 0.0;

signals:
    void frameReady(const QImage &image);

private:
    void read_serial();
    QImage render() const;

    sp_port *port = nullptr;
    QTimer timer;
    int count = 0;
};


#endif