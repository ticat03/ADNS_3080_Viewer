#include "Image.hpp"

using namespace std;


int main()
{
    // Variables
    Image img;
    double theta_estim = 0.0;
    std::string line;
    char c;
    bool input_result = false;

    // Keep trying to open the serial port
    while (!img.start_serial()) {};

    // Wait for a first pixel
    img.find_first_pixel();

    // Loop
    while (true) {
        // Read sensor frame
        img.read_image();
        // Read theta estimation
        sp_blocking_read(img.port, &c, 1, 1000);
        while (c != '\n') {
            line += c;
            sp_blocking_read(img.port, &c, 1, 1000);
        }
        // Convert the read value from string to double
        char* end = nullptr;
        theta_estim = std::strtod(line.c_str(), &end);
        line.clear();
        // Print the sensor frame and theta value to the screen
        input_result = img.print_image_and_check_input(img.frame, false, theta_estim);
        // If the "Esc" key was pressed, exit the program
        if (input_result) {
            sp_free_port(img.port);
            break;
        }
    }
}

