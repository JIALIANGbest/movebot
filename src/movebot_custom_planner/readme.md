
## 一、自定义规划器

### 1.1. 相关概念及数据结构
在移动机器人路径规划中，离不开三个基本概念，机器人的位置、运动路径、占据栅格地图。ros2中对应这三个概念的接口分别为：
```shell
# 路径
ros2 interface show nav_msgs/msg/Path
# 位置
ros2 interface show geometry_msgs/msg/PoseStamped
# 地图
ros2 interface show nav_msgs/msg/OccupancyGri
```
其中，地图数据结构如下：
```shell
# This represents a 2-D grid map
std_msgs/Header header
	builtin_interfaces/Time stamp
		int32 sec
		uint32 nanosec
	string frame_id

# MetaData for the map
MapMetaData info
	builtin_interfaces/Time map_load_time
		int32 sec
		uint32 nanosec
    # 分辨率 - 一个格子的长度
	float32 resolution
	# 地图尺寸
    uint32 width
	uint32 height
	# 地图的原点信息（几何原点位置）建图时生成的room.yaml中有存储原点信息
    geometry_msgs/Pose origin
		Point position
			float64 x
			float64 y
			float64 z
		Quaternion orientation
			float64 x 0
			float64 y 0
			float64 z 0
			float64 w 1

# 地图数据按行优先顺序排列，从 (0,0) 开始。
# 单元格 (1, 0) 将列在第二位，表示 x 方向上的下一个单元格。
# 单元格 (0, 1) 的索引等于 info.width，后跟 (1, 1)。
# 内部值取决于应用程序，但通常情况下，
# 0 表示未占用，1 表示肯定占用，
# -1 表示未知。
int8[] data
```
#### 1.1.1. 坐标换算

已知机器人的坐标(x,y)，求该坐标（栅格）在地图中的占用情况

横坐标：row = (x - info.origin.x) / info.resolution
纵坐标：col = (y - info.origin.y) / info.resolution

则在地图中，该坐标所在栅格的占用情况可以表示为：
occupied = data[row * info.width +col]

#### 1.1.2. 自定义全局规划器

实现自定义全局规划器，可以自行选择全局路径规划算法，或者定义多种路径规划算法以供使用。
自定义全局规划器需要继承并实现抽象类：nav2_core::GlobalPlanner

GlobalPlanner介绍：
1. 作用：
	输入：机器人当前位置（start pose）、目标位置（goal pose）
	输出：一条从起点到终点的 路径（nav_msgs::msg::Path），通常是离散的轨迹点。
2. 特点：
	依赖 全局代价地图（global costmap） 来规划路径。
	路径是“理想路径”，不包含低级控制信息。
3. 常见插件实现：
	nav2_navfn_planner（经典 Dijkstra/A*）
	smac_planner（基于A* / Hybrid A*）

GlobalPlanner节点生命周期：
	configure() → 插件初始化（拿参数、建资源、绑定 costmap）。
	activate() → 插件进入工作状态，可以真正处理请求。
	deactivate() → 暂停服务，释放运行时资源。
	cleanup() → 彻底清理资源（通常在节点关闭时调用）。

GlobalPlanner的路径规划实现
需要实现以下函数：
```cpp
nav_msgs::msg::Path createPlan(
        const geometry_msgs::msg::PoseStamped & start,
        const geometry_msgs::msg::PoseStamped & goal
    );
```

#### 1.1.3. 使用pluginlib动态加载组件

自定义全局规划器之后，需要使nav2能在运行过程中动态加载自定义的插件，这样自定义的插件才能生效。pluginlib是ros运行时加载插件的机制，使用pluginlib的流程如下：

1. 定义一个抽象接口类（本项目中使用nav2_core::GlobalPlanner）
2. 实现该接口（如本项目中的Movebot_custom_planner.hpp）
3. 将实现类注册为基类接口的一个插件
```cpp
// 如本项目中的movebot_custom_planner.cpp
#include "pluginlib/class_list_macros.hpp"
PLUGINLIB_EXPORT_CLASS(movebot_custom_planner::MovebotCustomPlanner, nav2_core::GlobalPlanner)
```
4. 在项目中引入pluginlib
在CMakeLists.txt中添加：
```cmake
# 引入插件
find_package(pluginlib REQUIRED)

# 自定义全局规划器插件
add_library(movebot_custom_planner_plugin SHARED src/movebot_custom_planner.cpp)
ament_target_dependencies(movebot_custom_planner_plugin nav2_core pluginlib)
install(
  TARGETS movebot_custom_planner_plugin
  RUNTIME DESTINATION lib/${PROJECT_NAME}
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
)

# 插件头文件
include_directories(include)
install(DIRECTORY include/ DESTINATION include/)

# 导出自定义插件描述文件
pluginlib_export_plugin_description_file(nav2_core movebot_custom_planner_plugin.xml)
```

在package.xml中导出插件描述文件
```xml
  <export>
    <build_type>ament_cmake</build_type>
    <nav2_core plugin="${prefix}/movebot_custom_planner_plugin.xml" />
  </export>
```
5. 创建插件描述文件（本项目中的movebot_custom_planner_plugin.xml）

```xml
<library path="movebot_custom_planner_plugin">
	<class name="movebot_custom_planner/MovebotCustomPlanner" type="movebot_custom_planner::MovebotCustomPlanner" base_class_type="nav2_core::GlobalPlanner">
	  <description>自定义全局路径规划器</description>
	</class>
</library>
```