import os

from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
from launch.actions import DeclareLaunchArgument
from launch.actions import IncludeLaunchDescription
from launch.actions import ExecuteProcess
from launch.actions import RegisterEventHandler
from launch.actions import TimerAction
from launch.event_handlers import OnProcessExit
from launch.substitutions import Command
from launch.substitutions import LaunchConfiguration
from launch_ros.parameter_descriptions import ParameterValue
from launch.launch_description_sources import PythonLaunchDescriptionSource

def generate_launch_description():
    """ 
    gazebo仿真过程: xacro --> urdf文件(rviz2) --> sdf(gazebo)
    将xacro文件转换为urdf文件可以使用xacro，将urdf文件转换为sdf文件可以使用gazebo-ros-pkgs工具包
    """

    use_sim_time = LaunchConfiguration('use_sim_time', default='true')

    # 获取模型xacro文件的路径
    share_direc = get_package_share_directory("movebot_sim_config")
    dft_xacro_path = os.path.join(share_direc, "urdf", "movebot/movebot.urdf.xacro")
    
    # 通过ros launch传入的命令行参数 xacro文件路径
    action_declare_xacro_path_arg = DeclareLaunchArgument(
        name="model", default_value=str(dft_xacro_path), description="加载的模型文件路径"
    )

    dft_gazebo_conf_path = os.path.join(share_direc, "world", "custom_room.world")

    # 通过xacro工具将xacro文件转换为urdf文件
    cmd_res = Command(['xacro ', LaunchConfiguration('model')])
    robot_description_value = ParameterValue(cmd_res, value_type=str)

    # 启动robot_state_publisher，发布机器人urdf配置到robot_description话题中
    action_robot_state_publisher = Node(
        package="robot_state_publisher", 
        executable="robot_state_publisher",
        parameters=[
            {"robot_description": robot_description_value},
            {"use_sim_time": use_sim_time}
        ]
    )

    # 启动gazebo，并加载默认配置dft_gazebo_conf_path
    action_gazebo_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([get_package_share_directory('gazebo_ros'), '/launch', '/gazebo.launch.py']),
        launch_arguments=[('world', dft_gazebo_conf_path), ('verbose', 'true')]
    )

    # 启动gazebo_spawn转化urdf配置文件为gazebo sdf文件
    # spawn_entity.py节点可以通过文件/话题/数据库/stdin四种方式加载urdf配置内容
    action_spawn_entity = Node(
        package='gazebo_ros',
        executable='spawn_entity.py',
        arguments=[
            '-topic', '/robot_description', 
            '-entity', 'movebot'
        ]
    )

    # 加载joint_state_broadcaster控制器，用于监听gazebo接口获取关节状态数据，并发布到/joint_state话题
    # movebot_joint_state_broadcaster 在movebot_ros2_controller.yaml中配置
    action_load_joint_state_controller = ExecuteProcess(
        cmd='ros2 control load_controller movebot_joint_state_broadcaster --set-state active'.split(' '),
        output='screen'
    )

    # 使用力矩控制轮子关节转动，注意最好不要跟diff_drive同时使用
    # action_load_effort_controller = ExecuteProcess(
    #     cmd='ros2 control load_controller movebot_effort_controller --set-state active'.split(' '),
    #     output='screen'
    # )

    # 使用差速驱动控制轮子运动
    action_load_diff_drive_controller = ExecuteProcess(
        cmd='ros2 control load_controller movebot_diff_drive_controller --set-state active'.split(' '),
        output='screen'
    )

    return LaunchDescription([
        # use_sim_time参数设置
        DeclareLaunchArgument('use_sim_time', default_value=use_sim_time,
                                             description='Use simulation (Gazebo) clock if true'),
        
        action_declare_xacro_path_arg,

        # 延迟启动robot_state_publisher
        TimerAction(
            period=3.0,
            actions=[action_robot_state_publisher]
        ),

        action_gazebo_launch,
        
        # 确保action_spawn_entity在gazebo启动完成之后再运行，此处使用定时动作有些粗暴
        # 由于spawn_entity启动时会尝试连接已运行的gz server，若没有则自己启动一个gz server并加载默认world
        # RegisterEventHandler的OnProcessExit只接受Node 和 ExecuteProcess对象
        TimerAction(
            period=5.0,
            actions=[action_spawn_entity]
        ),

        # 注册事件等待action_spawn_entity运行完成再启动action_joint_state_controller
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=action_spawn_entity,
                on_exit=[action_load_joint_state_controller]
            )
        ),

        # 注册事件等待上一个controller启动完成再启动effort_controller
        # RegisterEventHandler(
        #     event_handler=OnProcessExit(
        #         target_action=action_load_joint_state_controller,
        #         on_exit=[action_load_effort_controller]
        #     )
        # ),

        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=action_load_joint_state_controller,
                on_exit=[action_load_diff_drive_controller]
            )
        )
    ])