#pragma once
#include "sensor_msgs/msg/image.hpp"

double pixelToAngleDeg(double x) {
    return (160 - x) / 160 * 34.38;
}

struct BlueResult {
    int count;
    double center_x;
};

BlueResult findBlue(const sensor_msgs::msg::Image & img) {
    int count = 0;
    long sum_x = 0;
    for (unsigned int y = 0; y < img.height; y++) {
        for (unsigned int x = 0; x < img.width; x++) {
            int i = y * img.step + x * 3;
            int r = img.data[i];
            int g = img.data[i + 1];
            int b = img.data[i + 2];
            if (b > r + 25 && b > g + 10) {
                count = count + 1;
                sum_x = sum_x + x;
            }
        }
    }
    BlueResult result;
    result.count = count;
    result.center_x = 0;
    if (count > 0) {
        result.center_x = (double)sum_x / count;
    }
    return result;
}
