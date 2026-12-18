// emergency_subscriber.hpp
#ifndef EMERGENCY_SUBSCRIBER_HPP
#define EMERGENCY_SUBSCRIBER_HPP

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/bool.hpp>

#include "../../../usbSerial/usbSerial.h"

class EmergencySubscriber : public rclcpp::Node
{
public:
  EmergencySubscriber();

private:
  void emergency_callback(const std_msgs::msg::Bool::SharedPtr msg);
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr sub_;
  USBSerial serial;
  uint8_t transmit_data = 99;
  uint8_t receive_data = 0;
};

#endif  // EMERGENCY_SUBSCRIBER_HPP
