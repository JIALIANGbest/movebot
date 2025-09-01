import os
from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

"""
movebot启动总控制
1. 语音服务
2. 移动控制
"""

def generate_launch_description():

    movebot_app_path = get_package_share_directory("movebot_app")
    movebot_config_path = os.path.join(
        movebot_app_path, "config", "movebot_control.yaml"
    )

    movebot_speaker_node = Node(package="movebot_app", executable="speaker")

    movebot_controller_node = Node(
        package="movebot_app",
        executable="movebot_control",
        parameters=[movebot_config_path],
    )

    return LaunchDescription([
        movebot_speaker_node, 
        movebot_controller_node
    ])
