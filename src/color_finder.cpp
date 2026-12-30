#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "blue_finder.hpp"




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
