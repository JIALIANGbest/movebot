/**
 * @file movebot_custom_planner.cpp
 * @author JayLiang
 * @date 2025-08-28
 * @description
 * @copyright Copyright (c) 2025 JayLiang
 */

#include "movebot_custom_planner/movebot_custom_planner.hpp"
#include "nav2_util/node_utils.hpp"

namespace movebot_custom_planner
{

    void MovebotCustomPlanner::configure(
        const rclcpp_lifecycle::LifecycleNode::WeakPtr &parent,
        std::string name, std::shared_ptr<tf2_ros::Buffer> tf,
        std::shared_ptr<nav2_costmap_2d::Costmap2DROS> costmap_ros)
    {
        /* 初始化规划器所需要的数据 - 用于路径规划 */
        buffer_ = tf;
        name_ = name;
        global_frame_ = costmap_ros->getGlobalFrameID();
        costmap_ = costmap_ros->getCostmap();

        node_ = parent;
        auto node = parent.lock();
        logger_ = node->get_logger();
        clock_ = node->get_clock();

        /* 将分辨率设置为参数，可以在运行时更改 */
        nav2_util::declare_parameter_if_not_declared(
            node_, name_ + ".interpolation_resolution", rclcpp::ParameterValue(0.1));
        node->get_parameter(name_ + ".interpolation_resolution", interpolation_resolution_);
    }

    void MovebotCustomPlanner::cleanup()
    {

        RCLCPP_INFO(logger_, "正在清理插件：%s", name_.c_str());
    }

    void MovebotCustomPlanner::activate()
    {
        RCLCPP_INFO(logger_, "正在激活插件：%s", name_.c_str());
    }

    void MovebotCustomPlanner::deactivate()
    {
        RCLCPP_INFO(logger_, "正在停用插件：%s", name_.c_str());
    }

    nav_msgs::msg::Path MovebotCustomPlanner::createPlan(
        const geometry_msgs::msg::PoseStamped &start,
        const geometry_msgs::msg::PoseStamped &goal)
    {
        (void)start;
        (void)goal;
        nav_msgs::msg::Path global_path;
        return global_path;
    }

} // namespace movebot_custom_planner

#include "pluginlib/class_list_macros.hpp"
PLUGINLIB_EXPORT_CLASS(movebot_custom_planner::MovebotCustomPlanner, nav2_core::GlobalPlanner)