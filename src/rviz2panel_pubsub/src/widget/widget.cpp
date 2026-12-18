/*
 * Copyright (c) 2024 NITK.K ROS-Team
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "widget/widget.hpp"


namespace rviz2panel_pubsub
{

ExampleWidget::ExampleWidget(QWidget * parent = nullptr)
: rviz_common::Panel(parent)
{
  // UIの初期化
  ui.setupUi(this);
  
}

void ExampleWidget::onInitialize()
{
  auto node = this->getDisplayContext()
                ->getRosNodeAbstraction().lock()
                ->get_raw_node();

  joint_sub_ = node->create_subscription<sensor_msgs::msg::JointState>(
    "/joint_states",
    rclcpp::SensorDataQoS(),
    [this](sensor_msgs::msg::JointState::SharedPtr msg){
      std::lock_guard<std::mutex> lock(joint_mtx_);
      latest_joint_ = std::move(msg);
    }
  );

  dxl_sub_ = node->create_subscription<dynamixel_interfaces::msg::DynamixelState>(
    "/dynamixel_hardware_interface/dxl_state",
    rclcpp::SensorDataQoS(),
    [this](dynamixel_interfaces::msg::DynamixelState::SharedPtr dxl_msg){
      std::lock_guard<std::mutex> lock(dxl_mtx_);
      latest_dxl_ = std::move(dxl_msg);
    }
  );

  timer_.setInterval(1000 / 30);
  timer_.start();
  connect(&timer_, &QTimer::timeout, this, &ExampleWidget::onTimer);
}

void ExampleWidget::onTimer()
{
  sensor_msgs::msg::JointState::SharedPtr msg;

  {
    std::lock_guard<std::mutex> lock(joint_mtx_);
    msg = latest_joint_;
  }

  dynamixel_interfaces::msg::DynamixelState::SharedPtr dxl_msg;

  {
    std::lock_guard<std::mutex> lock(dxl_mtx_);
    dxl_msg = latest_dxl_;
  }

  if (!msg) return;
  if (msg->position.empty()) return;

  if (!dxl_msg) return;
  if (dxl_msg->present_current.empty()) return;

  if (!dxl_msg) return;
  if (dxl_msg->voltage.empty()) return;

  QString text;
  QString dxl_text;
  QString dxl_volt_text;

  std::map<std::string, double> joint_map;
  static std::map<std::string, double> dxl_curr_map;
  static std::map<std::string, double> dxl_volt_map;

  const size_t n = std::min(msg->name.size(), msg->position.size());
  for (size_t i = 0; i < n; ++i) {
    joint_map[msg->name[i]] = msg->position[i];
  }

  const size_t n_dxl = std::min(dxl_msg->id.size(), dxl_msg->present_current.size());
  for (size_t i = 0; i < n_dxl; ++i) {
    dxl_curr_map[std::to_string(dxl_msg->id[i])] = dxl_msg->present_current[i];
  }

  const size_t n_v_dxl = std::min(dxl_msg->id.size(), dxl_msg->voltage.size());
  for (size_t i = 0; i < n_v_dxl; ++i) {
    dxl_volt_map[std::to_string(dxl_msg->id[i])] = dxl_msg->voltage[i];
  }



// 各関節の表示したい順番
  std::vector<std::string> order = {
    "base_link_to_c_1",
    "c_1_to_c_2",
    "c_2_to_c_3",
    "c_3_to_c_4",
    "c_4_to_c_5",
    "c_5_to_c_hand",
    "gripper_joint"
  };

  //各関節の表示名
  std::vector<std::string> display_name = {
    "Joint 0",
    "Joint 1",
    "Joint 2",
    "Joint 3",
    "Joint 4",
    "Joint 5",
    "gripper"
  };

  std::vector<std::string> curr_order = {
    "0",
    "1",
    "3",
    "5",
    "6",
    "7",
    "8"
  };

  for (size_t i = 0; i < order.size(); ++i) {
    const auto& name = order[i];
    const auto& label = display_name[i];

    if (joint_map.count(name)) {
      double deg = joint_map[name] * 180.0 / M_PI;

      text += QString("%1 : %2 [deg]\n")
              .arg(QString::fromStdString(label))  // ← こっち使う
              .arg(QString::number(deg, 'f', 2));
    }
  }

  for (size_t i = 0; i < curr_order.size(); ++i) {
    const auto& curr_name = curr_order[i];
    const auto& curr_label = display_name[i];

    if (dxl_curr_map.count(curr_name)) {
      double current = dxl_curr_map[curr_name] * 2.69;

      dxl_text += QString("%1 : %2 [mA]\n")
              .arg(QString::fromStdString(curr_label))  
              .arg(QString::number(current, 'f', 2));
    }
  }

  for (size_t i = 0; i < curr_order.size(); ++i) {
    const auto& volt_name = curr_order[i];
    const auto& volt_label = display_name[i];

    if (dxl_volt_map.count(volt_name)) {
      double voltage = dxl_volt_map[volt_name] / 10;

      dxl_volt_text += QString("%1 : %2 [V]\n")
              .arg(QString::fromStdString(volt_label))  
              .arg(QString::number(voltage, 'f', 2));
    }
  }

  ui.example_label->setText(text);
  ui.example_label_2->setText(dxl_text);
  ui.example_label_3->setText(dxl_volt_text);
}

} // namespace rviz2panel_pubsub

#include <pluginlib/class_list_macros.hpp>
PLUGINLIB_EXPORT_CLASS(rviz2panel_pubsub::ExampleWidget, rviz_common::Panel)