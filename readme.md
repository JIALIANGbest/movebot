# ros2移动机器人movebot

## 1.项目介绍
<p float="left">
 <img src="docs/output.gif" width="400">
</p>
本项目使用ros2作为基础框架，使用nav2作为导航框架，机器人仿真模型使用xacro+urdf描述，仿真环境使用gazebo作为基础平台，并在其中创建机器人的世界模型。

移动机器人movebot的基本功能：通过配置文件指定机器人目标点，启动之后机器人将在各个目标点之间移动，并进行照片采样保存到本地。

各功能包功能如下：
- movebot_sim_config 机器人描述文件，包含仿真相关配置、机器人导航配置
- movebot_app 机器人导航应用、自动巡检 Python 代码
- movebot_control 机器人导航应用 C++ 代码
- movebot_interfaces  自动巡检相关接口
- movebot_custom_planner 自定义全局规划器插件

## 2.使用方法

本项目开发平台信息如下：

- 系统版本： Ubunt22.04
- ROS 版本：ROS 2 Humble
- gazebo版本：11.10.2
- 语音播报：espeak-ng


### 2.1安装

本项目建图采用 slam-toolbox，导航采用 Navigation 2 ,仿真采用 Gazebo，运动控制采用 ros2-control 实现，构建之前请先安装依赖，指令如下：

1. 安装 SLAM 和 Navigation 2

```shell
sudo apt install ros-$ROS_DISTRO-nav2-bringup ros-$ROS_DISTRO-slam-toolbox  
sudo apt install ros-humble-nav2-*
```

自定义导航
```shell
# pluginlib - ros功能包中动态加载、卸载插件的c++库
sudo apt install ros-$ROS_DISTRO-pluginlib -y
```

2. 安装仿真相关功能包

gazebo及相关插件：
```shell
sudo apt install gazebo ros-$ROS_DISTRO-gazebo-ros-pkgs
# 或者直接安装所有的gazebo-ros相关插件
sudo apt install ros-humble-gazebo-*
```

仿真建模相关：
```shell
sudo apt install ros-$ROS_DISTRO-robot-state-publisher ros-$ROS_DISTRO-joint-state-publisher ros-$ROS_DISTRO-ros2-controllers ros-$ROS_DISTRO-xacro ros-$ROS_DISTRO-joint-state-publisher-gui
```

3. 安装语音合成和图像相关功能包

```shell
sudo apt install python3-pip  -y
sudo apt install espeak-ng -y
sudo pip3 install espeakng
sudo apt install ros-$ROS_DISTRO-tf-transformations
sudo pip3 install transforms3d
```

4. 其他功能包或者插件安装

```shell
# rqt工具
sudo apt install ros-${ROS_DISTRO}-rqt
# 使用rqt中的tf功能需要额外安装：
sudo apt install ros-${ROS_DISTRO}-rqt-tf-tree
rqt --clear-config
```

### 2.2运行

安装完成依赖后，可以使用 colcon 工具进行构建和运行。

构建功能包

```shell
colcon build
```

运行仿真

```shell
source install/setup.bash
ros2 launch movebot_sim_config gazebo_sim.launch.py
```

运行导航

```shell
source install/setup.bash
ros2 launch movebot_sim_config nav2.launch.py
```

运行自动巡检

```shell
source install/setup.bash
ros2 launch movebot_control movebot.launch.py
```

## 3. 地图构建和导航参考

文档路径：src/movebot_sim_config/docs

地图创建的第二种方式：Cartographer

安装：
```shell
sudo apt install ros-humble-cartographer
sudo apt install ros-humble-cartographer-ros
```