#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"            // NEW

using namespace std::chrono_literals;

class HelloNode : public rclcpp::Node {
public:
  HelloNode() : Node("hello_node") {
    RCLCPP_INFO(this->get_logger(), "hello from a class");
    pub_ = this->create_publisher<std_msgs::msg::Int32>("tick", 10);   // NEW
    timer_ = this->create_wall_timer(1s, std::bind(&HelloNode::onTimer, this));
  }

private:
  void onTimer() {
    std_msgs::msg::Int32 msg;                // NEW
    msg.data = count_;                       // NEW
    pub_->publish(msg);                      // NEW
    RCLCPP_INFO(this->get_logger(), "tick %d", count_);
    count_++;
  }

  rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr pub_;   // NEW
  rclcpp::TimerBase::SharedPtr timer_;
  int count_ = 0;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<HelloNode>());
  rclcpp::shutdown();
  return 0;
}
