from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    return LaunchDescription([
        DeclareLaunchArgument(
            "standalone_arm_mode",
            default_value="true",
            description="Enable arm joystick input at startup without a mode publisher.",
        ),
        IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                PathJoinSubstitution([
                    FindPackageShare("new_arm_moveit_config"),
                    "launch",
                    "servo_example.launch.py",
                ])
            ),
            launch_arguments={
                "standalone_arm_mode": LaunchConfiguration("standalone_arm_mode"),
            }.items(),
        ),
        Node(package="emer_sub", executable="emer_sub", name="emer_sub", output="log"),
    ])
