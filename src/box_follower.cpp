#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <algorithm>
#include <cmath>


double pixelToAngleDeg(double x) {
    return (160 - x) / 160 * 34.38;
}


int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<rclcpp::Node>("box_follower");
    auto cmd_pub = node->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);
    node->declare_parameter<double>("kp", 1.0);

    auto subscriber = node->create_subscription<sensor_msgs::msg::Image>(
        "/image_raw", 10,
        [&](sensor_msgs::msg::Image::SharedPtr msg) {
            int count = 0;
            long sum_x = 0;

            for (unsigned int y = 0; y < msg->height; y++) {
                for (unsigned int x = 0; x < msg->width; x++) {
                    int i = y * msg->step + x * 3;
                    int r = msg->data[i];
                    int g = msg->data[i + 1];
                    int b = msg->data[i + 2];

                    if (b > r + 25 && b > g + 10) {
                        count = count + 1;
                        sum_x = sum_x + x;
                    }
                }
            }

            if (count < 50) {
                RCLCPP_INFO(node->get_logger(), "no blue box in view");
                geometry_msgs::msg::Twist stop;
                cmd_pub->publish(stop);
                return;
            }

            float center_x = (float)sum_x / count;
            double angle_rad = pixelToAngleDeg(center_x) * M_PI / 180.0;
            geometry_msgs::msg::Twist cmd;
            cmd.angular.z = std::clamp(node->get_parameter("kp").as_double() * angle_rad, -0.5, 0.5);
            cmd_pub->publish(cmd);
            const char * where = "CENTER";
            if (center_x < msg->width / 3.0) {
                where = "LEFT";
            } else if (center_x > 2.0 * msg->width / 3.0) {
                where = "RIGHT";
            }

            RCLCPP_INFO(node->get_logger(),
                "blue box: %d pixels, x=%.0f -> %s, angle=%.1f deg", count, center_x, where, pixelToAngleDeg(center_x));
        });

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
