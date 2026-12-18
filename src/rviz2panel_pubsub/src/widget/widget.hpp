/*
 * Copyright (c) 2024 NITK.K ROS-Team
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef RVIZ2PANEL_PUBSUB_WIDGET_HPP_
#define RVIZ2PANEL_PUBSUB_WIDGET_HPP_

// 作成した.uiファイル名によって変わる
// xxx.ui -> ui_xxx.h
#include "ui_rviz2panel_pubsub.h"
#include <QTimer>

// Q_MOC_RUN is defined when this file is processed by moc
#ifndef Q_MOC_RUN
#include <rviz_common/panel.hpp>

#include <rviz_common/config.hpp>
#include <rviz_common/display_context.hpp>

#include "rviz2panel_pubsub/qt_node_pub_handler.hpp"
#include "rviz2panel_pubsub/qt_node_sub_handler.hpp"

#include <sensor_msgs/msg/joint_state.hpp>
#include "dynamixel_interfaces/msg/dynamixel_state.hpp"

#include <cmath>
#include <mutex> //同時接続を防ぐ

#endif

namespace rviz2panel_pubsub
{

// Widgetのクラス
class ExampleWidget : public rviz_common::Panel
{
public:
  // 初期化
  explicit ExampleWidget(QWidget *);

public:
// rviz_commonのAPI : デフォルトの実装は空なので、必要に応じてオーバーライドする
  void onInitialize() override;
  void load(const rviz_common::Config & config) override {
    rviz_common::Panel::load(config);
  }
  void save(rviz_common::Config config) const override {
    rviz_common::Panel::save(config);
  }

private:
  // ボタンがクリックされたときの処理
  
  void onTimer();

private:
  QTimer timer_;
  Ui::ExampleWidget ui;

  rclcpp::Subscription<sensor_msgs::msg::JointState>::SharedPtr joint_sub_;
  sensor_msgs::msg::JointState::SharedPtr latest_joint_;
  std::mutex joint_mtx_;

  rclcpp::Subscription<dynamixel_interfaces::msg::DynamixelState>::SharedPtr dxl_sub_;
  dynamixel_interfaces::msg::DynamixelState::SharedPtr latest_dxl_;
  std::mutex dxl_mtx_;
  // パブリッシャのハンドラ
  QtNodePubHandler<std_msgs::msg::String> qt_node_pub_handler_;
  QtNodeSubHandler<std_msgs::msg::String> qt_node_sub_handler_;
};

} // namespace rviz2panel_pubsub

#endif //RVIZ2PANEL_PUBSUB_WIDGET_HPP_