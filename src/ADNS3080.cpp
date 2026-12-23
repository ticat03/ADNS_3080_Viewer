#include "ADNS3080.hpp"
#include <iostream>
#include <cstring>

/* Helper function for error handling. */
int check(enum sp_return result)
{
	/* For this example we'll just exit on any error by calling abort(). */
	char *error_message;

	switch (result) {
	case SP_ERR_ARG:
		printf("Error: Invalid argument.\n");
		abort();
	case SP_ERR_FAIL:
		error_message = sp_last_error_message();
		printf("Error: Failed: %s\n", error_message);
		sp_free_error_message(error_message);
		abort();
	case SP_ERR_SUPP:
		printf("Error: Not supported.\n");
		abort();
	case SP_ERR_MEM:
		printf("Error: Couldn't allocate memory.\n");
		abort();
	case SP_OK:
	default:
		return result;
	}
}

// Constructor
ADNS3080::ADNS3080(QObject *parent) : QObject(parent) {
    connect(&timer, &QTimer::timeout, this, &ADNS3080::read_serial);
}

// Destructor
ADNS3080::~ADNS3080() {
    if (port) {
        sp_close(port);
        sp_free_port(port);
    }
}

// Function to attempt to open the serial port
bool ADNS3080::start_serial() {
    struct sp_port **port_list;
    enum sp_return result = sp_list_ports(&port_list);

    if (result == SP_OK) // If the ports list is not empty
    {
        // Go through each serial port in the list
        int vid = 0, pid = 0;
        for (int i = 0; port_list[i] != NULL; i++)
        {
            // Obtain the port's vid and pid
            enum sp_return result_vid_pin = sp_get_port_usb_vid_pid(port_list[i], &vid, &pid);

            // Raspberry Pi Pico -> VID 0x2E8A; Arduino-Pico Framework -> PID 0xF00A
            if (vid == 0x2E8A && pid == 0xF00A) { // if the device was found
                // Get the serial port's name
                char* port_name = sp_get_port_name(port_list[i]);
                printf("Found a Raspberry Pi Pico at port %s\n", port_name);
                
                // Wait for a bit to let linux setup permissions for the usb device
                QThread::msleep(500);

                // Start the serial port
                port = port_list[i];
                check(sp_open(port, SP_MODE_READ));

                // Serial port configuration
                check(sp_set_baudrate(port, 115200));
                check(sp_set_bits(port, 8));
                check(sp_set_parity(port, SP_PARITY_NONE));
                check(sp_set_stopbits(port, 1));
                check(sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE));
                check(sp_set_dtr(port, SP_DTR_ON));
                check(sp_set_rts(port, SP_RTS_ON));

                printf("Serial port successfully opened and configured.\n");

                timer.start(5);
                return true;
            }
        }
    }

    return false;
}

void ADNS3080::read_serial() {
    uint8_t buffer[4096];
    int n = sp_nonblocking_read(port, buffer, sizeof(buffer));
    if (n < 0) {
        timer.stop();
        qWarning() << "Serial read failed";
        return;
    }

    constexpr int PIXELS = IMG_LEN * IMG_LEN;
    uint8_t theta_bytes[sizeof(float)];

    for (int i = 0; i < n; i++) {
        const uint8_t byte = buffer[i];

        if (count < PIXELS) {
            if (!(byte & 0x80)) {
                count = 0;
                continue;
            }
            if (byte & 0x40) {
                count = 0;
            } else if (count == 0) {
                continue;
            }

            frame[count / IMG_LEN][count % IMG_LEN] = (byte & 0x3F) * 255 / 63;
            count++;
        } else {
            theta_bytes[count - PIXELS] = byte;
            count++;

            if (count == PIXELS + sizeof(float)) {
                float value;
                std::memcpy(&value, theta_bytes, sizeof(value));
                theta = value;
                emit frameReady(render());
                count = 0;
            }
        }
    }
}

QImage ADNS3080::render() const {
    QImage raw(&frame[0][0], IMG_LEN, IMG_LEN, IMG_LEN, QImage::Format_Grayscale8);
    QImage big = raw.scaled(400, 400).convertToFormat(QImage::Format_RGB32);
    return big;
}   