#include <algorithm>
#include <chrono>
#include <cmath>
#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals;

double normalizeAngle(double angle) {
    while (angle > M_PI) {
        angle = angle - 2.0 * M_PI;
    }
    while (angle < -M_PI) {
        angle = angle + 2.0 * M_PI;
    }
    return angle;
}

class HeadingPid : public rclcpp::Node {
public:
    HeadingPid() : Node("heading_pid") {
        this->declare_parameter("kp", 1.0);
        this->declare_parameter("target_deg", 90.0);
        this->declare_parameter("max_turn", 0.5);

        sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
            "/odom", 10,
            std::bind(&HeadingPid::onOdom, this, std::placeholders::_1));

        pub_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

        timer_ = this->create_wall_timer(
            100ms, std::bind(&HeadingPid::controlLoop, this));
    }

private:
    void onOdom(const nav_msgs::msg::Odometry::SharedPtr msg) {
        double z = msg->pose.pose.orientation.z;
        double w = msg->pose.pose.orientation.w;
        heading_ = normalizeAngle(2.0 * std::atan2(z, w));
        haveHeading_ = true;
    }

    void controlLoop() {
        if (!haveHeading_) {
            return;
        }

        double kp = this->get_parameter("kp").as_double();
        double targetDeg = this->get_parameter("target_deg").as_double();
        double maxTurn = this->get_parameter("max_turn").as_double();

        double target = targetDeg * M_PI / 180.0;
        double error = normalizeAngle(target - heading_);

        double turn = kp * error;
        turn = std::clamp(turn, -maxTurn, maxTurn);

        geometry_msgs::msg::Twist cmd;
        cmd.angular.z = turn;
        pub_->publish(cmd);

        RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 500,
                             "heading = %.1f deg, error = %.1f deg, turn = %.2f rad/s",
                             heading_ * 180.0 / M_PI, error * 180.0 / M_PI, turn);
    }

    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr sub_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_;
    rclcpp::TimerBase::SharedPtr timer_;
    double heading_ = 0.0;
    bool haveHeading_ = false;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<HeadingPid>());
    rclcpp::shutdown();
    return 0;
}
