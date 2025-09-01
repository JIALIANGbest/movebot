
1. nav2安装

```bash

sudo apt install ros-$ROS_DISTRO-navigation2

sudo apt install ros-$ROS_DISTRO-nav2-bringup

```
nav2_bringup 是 Nav2 的“官方快捷启动包”，帮你快速把导航系统的各个组件拉起来，适合初学、调试和实验。等熟悉nav2之后，可以自己拆分 launch 文件，做针对性优化。


2. 配置nav2参数

首先将bringup的param参数复制一份到配置目录
```bash

cp /opt/ros/humble/share/nav2_bringup/params/nav2_params.yaml ./config/
```
1）统一坐标系
本功能包中构建的机器人的基坐标系为base_footprint，在nav2_params.yaml中，将原本为base_link的部分修改为base_footprint。（或者也可以尝试将所有的base_footprint修改为base_link）。这样能解决rviz2中的地图与栅格之间的偏差问题。

3. 仿真启动

```bash

ros2 launch movebot_sim_config gazebo_sim.launch.py

ros2 launch movebot_sim_config nav2.launch.py

```

在打开的rviz2中，点击 2D Pose Estimate 按钮，在地图中找到机器人大概的位置和方向（鼠标左键按住拖拽），这样就能定位机器人当前位置。并且会生成全局代价地图和局部代价地图。
全局代价地图：Global Planner -> Global Costmap
局部代价地图：Controller -> Local Costmap

4. Nav2单点导航与路点导航

1）单点导航
在rviz2中点击 Nav2 Goal，鼠标左键长按地图中需要导航的目标点，选择目标方向。nav2即可自行规划路径。

2）路点导航
意思是在你去目的地的路上，你还需要去一些别的目标点。nav2在规划路径时会将这些地点以及最终的目标点都规划在导航线路中。
在rviz2中点击

常用命令行：
```shell

# 查看map -> laser_link的坐标变换
ros2 run tf2_ros tf2_echo map laser_link

# 虚拟机ip地址不存在的问题解决：
sudo dhclient -v

```


5. 在代码中发布导航

1）单点导航 - 使用action命令行

```shell

# 查看nav2支持的相关动作(单点导航动作：/navigate_to_pose，接口：nav2_msgs/action/NavigateToPose)
ros2 action list -t

# 查看该接口的数据结构
ros2 interface show nav2_msgs/action/NavigateToPose

# 发送动作目标
ros2 action send_goal /navigate_to_pose nav2_msgs/action/NavigateToPose "{pose: {header: {frame_id: map}, pose: {position: {x: 2.0, y: 1.0, z: 0.0}}}}" --feedback
```

2）路点导航
```shell
# 查看路点导航的action: /follow_waypoints [nav2_msgs/action/FollowWaypoints]
ros2 action list -t | grep nav

# 多点导航的数据结构
ros2 interface show nav2_msgs/action/FollowWaypoints

```

