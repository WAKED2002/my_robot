#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

class ListenerNode : public rclcpp::Node {
public:
  ListenerNode() : Node("listener_node") {
    sub_ = this->create_subscription<std_msgs::msg::Int32>(
      "tick", 10,
      std::bind(&ListenerNode::onTick, this, std::placeholders::_1));
  }

private:
  void onTick(const std_msgs::msg::Int32::SharedPtr msg) {
    RCLCPP_INFO(this->get_logger(), "I heard %d", msg->data);
  }

  rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr sub_;
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ListenerNode>());
  rclcpp::shutdown();
  return 0;
}
