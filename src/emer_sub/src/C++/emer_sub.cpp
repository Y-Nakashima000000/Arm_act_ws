// emergency_subscriber.cpp
#include "emer_sub.hpp"

EmergencySubscriber::EmergencySubscriber()
: Node("emergency_subscriber_node"), serial("/dev/ttyXAO0", 115200, 1)
{
  serial.clearBuf();
  sub_ = this->create_subscription<std_msgs::msg::Bool>(
    "/emergency",
    rclcpp::QoS(10),
    std::bind(&EmergencySubscriber::emergency_callback, this, std::placeholders::_1)
  );

  // RCLCPP_INFO(this->get_logger(),
  //             "Emergency Subscriber Node started, waiting for /emergency topic...");
}

void EmergencySubscriber::emergency_callback(const std_msgs::msg::Bool::SharedPtr msg)
{
  if (msg->data) {
    // RCLCPP_WARN(this->get_logger(), "!!! EMERGENCY ON !!!");
    transmit_data = 0;
    serial.transmitBytes(&transmit_data, 1);
  } else {
    // RCLCPP_INFO(this->get_logger(), "Emergency cleared.");
    transmit_data = 1;
    serial.transmitBytes(&transmit_data, 1);
  }

  //serial.receiveBytes(&receive_data, 1);

  //RCLCPP_INFO(this -> get_logger(), "transmited: %d, received: %d", transmit_data, receive_data);
}
