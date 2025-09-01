cmake_minimum_required(VERSION 3.8)
project(movebot_custom_planner)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(nav2_core REQUIRED)
find_package(pluginlib REQUIRED)
find_package(nav2_util REQUIRED)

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

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

# 导出自定义插件描述文件
pluginlib_export_plugin_description_file(nav2_core movebot_custom_planner_plugin.xml)

ament_package()
