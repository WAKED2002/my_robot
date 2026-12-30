#include <iostream>
#include "blue_finder.hpp"

int main() {
    // make a fake picture: 320 wide, 240 high, all gray
    sensor_msgs::msg::Image img;
    img.width = 320;
    img.height = 240;
    img.step = 960;
    img.data.assign(960 * 240, 128);

    // paint a blue rectangle: columns 100-119, rows 50-79
    for (int y = 50; y <= 79; y++) {
        for (int x = 100; x <= 119; x++) {
            int i = y * 960 + x * 3;
            img.data[i] = 0;
            img.data[i + 1] = 0;
            img.data[i + 2] = 255;
        }
    }

    // ask findBlue what it sees
    BlueResult found = findBlue(img);
    std::cout << "count = " << found.count
              << ", center_x = " << found.center_x << std::endl;

    // compare with our hand answer
    if (found.count == 600 && found.center_x == 109.5) {
        std::cout << "PASS" << std::endl;
        return 0;
    }
    std::cout << "FAIL" << std::endl;
    return 1;
}
