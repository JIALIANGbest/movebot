import os

from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
from launch.actions import DeclareLaunchArgument
from launch.substitutions import Command
from launch.substitutions import LaunchConfiguration
from launch_ros.parameter_descriptions import ParameterValue

def generate_launch_description():
    """ 使用launch来启动robot_state_publisher """

    # 获取first_robot.urdf的路径
    share_direc = get_package_share_directory("movebot_sim_config")
    urdf_path = os.path.join(share_direc, "urdf", "first_robot.urdf")
    action_declare_urdf_path_arg = DeclareLaunchArgument(
        name="model", default_value=str(urdf_path), description="加载的模型文件路径"
    )
    rviz2_conf_path = os.path.join(share_direc, "config", "display_robot_config.rviz")

    # 通过文件路径获取urdf内容，并转换为参数值对象
    cmd_res = Command(['xacro ', LaunchConfiguration('model')])
    robot_description_value = ParameterValue(cmd_res, value_type=str)

    # 启动robot_state_publisher/joint_state_publisher/rviz2节点
    action_robot_state_publisher = Node(
        package="robot_state_publisher", 
        executable="robot_state_publisher",
        parameters=[{"robot_description": robot_description_value}]
    )

    action_joint_state_publisher = Node(
        package="joint_state_publisher",
        executable="joint_state_publisher"
    )

    action_rviz2 = Node(
        package="rviz2",
        executable="rviz2",
        arguments=['-d', rviz2_conf_path]
    )

    return LaunchDescription([
        action_declare_urdf_path_arg,
        action_robot_state_publisher,
        action_joint_state_publisher,
        action_rviz2
    ])