// main.cpp
#include <rclcpp/rclcpp.hpp>
#include "emer_sub.hpp"

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto node = std::make_shared<EmergencySubscriber>();
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
