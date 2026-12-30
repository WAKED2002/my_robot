#include "rclcpp/rclcpp.hpp"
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


int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<rclcpp::Node>("color_finder");

    auto subscriber = node->create_subscription<sensor_msgs::msg::Image>(
        "/image_raw", 10,
        [&](sensor_msgs::msg::Image::SharedPtr msg) {
            BlueResult found = findBlue(*msg);

            if (found.count < 50) {
                RCLCPP_INFO(node->get_logger(), "no blue box in view");
                return;
            }

            float center_x = found.center_x;
            const char * where = "CENTER";
            if (center_x < msg->width / 3.0) {
                where = "LEFT";
            } else if (center_x > 2.0 * msg->width / 3.0) {
                where = "RIGHT";
            }

            RCLCPP_INFO(node->get_logger(),
                "blue box: %d pixels, x=%.0f -> %s, angle=%.1f deg", found.count, center_x, where, pixelToAngleDeg(center_x));
        });

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
