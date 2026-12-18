#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"
#include "trajectory_msgs/msg/joint_trajectory.hpp"
#include "trajectory_msgs/msg/joint_trajectory_point.hpp"

using namespace std::chrono_literals;

class GripperNode : public rclcpp::Node {
public:
    GripperNode() : Node("gripper_control"){
        joy_sub_ = this->create_subscription<sensor_msgs::msg::Joy>("joy", 10, std::bind(&GripperNode::JoyCallback, this, std::placeholders::_1));
        joint_pub_ = this->create_publisher<trajectory_msgs::msg::JointTrajectory>("gripper_controller/joint_trajectory", 10);
        RCLCPP_INFO(this->get_logger(), "gripper_control node started");
    }

private:
    void JoyCallback(const sensor_msgs::msg::Joy::SharedPtr joy){
        int RIGHT_JOY_BUTTON = joy->buttons[8];
        int L2 = joy->buttons[9];
        int R2 = joy->buttons[10];

        if(RIGHT_JOY_BUTTON == 1){
            if(R2 == 1 && prev_R2_ == 0){
                PublishGripperCommand(gripper_open_rad);
                RCLCPP_INFO(this->get_logger(), "Gripper Open");
            }
            if(L2 == 1 && prev_L2_ == 0){
                PublishGripperCommand(gripper_close_rad);
                RCLCPP_INFO(this->get_logger(), "Gripper Close");
            }   
        }
    }

    void PublishGripperCommand(double position){
        trajectory_msgs::msg::JointTrajectory traj_msg;
        traj_msg.joint_names.push_back("gripper_joint");

        trajectory_msgs::msg::JointTrajectoryPoint point;
        point.positions.push_back(position);
        point.time_from_start = rclcpp::Duration::from_seconds(2.0);

        traj_msg.points.push_back(point);

        joint_pub_->publish(traj_msg);
    }
    int prev_L2_ = 0;
    int prev_R2_ = 0;
    const double gripper_open_rad = -1.17;
    const double gripper_close_rad = 0.1;
    rclcpp::Publisher<trajectory_msgs::msg::JointTrajectory>::SharedPtr joint_pub_;
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr joy_sub_;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<GripperNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
