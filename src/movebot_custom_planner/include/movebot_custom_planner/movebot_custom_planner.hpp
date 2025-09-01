#ifndef MOVEBOT_CUSTOM_PLANNER_HPP__
#define MOVEBOT_CUSTOM_PLANNER_HPP__

#include <memory>
#include <string>
#include "rclcpp/rclcpp.hpp"
#include "nav2_core/global_planner.hpp"
#include "tf2_ros/buffer.hpp"
#include "nav_msgs/msg/path.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "nav_msgs/msg/occupancy_grid.hpp"
#include "nav2_util/lifecycle_node.hpp"
#include "nav2_util/robot_utils.hpp"
#include "nav2_costmap_2d/costmap_2d_ros.hpp"

namespace movebot_custom_planner
{

/**
 * @desc 全局规划器：根据全局代价地图规划 理想路径，不包含底层控制信息
*/
class MovebotCustomPlanner: public nav2_core::GlobalPlanner
{
public:
    MovebotCustomPlanner() = default;
    ~MovebotCustomPlanner() = default;

    /**
     * @brief                插件初始化 - 参数加载，资源绑定，获取地图和tf信息
     * @param parent         生命周期节点指针，可以声明/获取参数，创建 topic/服务
     * @param name           插件实例名称
     * @param tf             用于提供坐标变化信息
     * @param costmap_ros    全局代价地图 - 用于路径规划
    */
    void configure(
    const rclcpp_lifecycle::LifecycleNode::WeakPtr & parent,
    std::string name, std::shared_ptr<tf2_ros::Buffer> tf,
    std::shared_ptr<nav2_costmap_2d::Costmap2DROS> costmap_ros) override;

    /**
     * @brief 插件生命周期管理 - 插件清理
    */
    void cleanup() override;

    /**
     * @brief 插件生命周期管理 - 插件激活
    */
    void activate() override;

    /**
     * @brief 插件生命周期管理 - 插件注销
    */
    void deactivate() override;
    
    /**
     * @brief           路径规划
     * @param start     坐标起点
     * @param goal      坐标终点
     * @return          最终的规划路径
    */
    nav_msgs::msg::Path createPlan(
        const geometry_msgs::msg::PoseStamped & start,
        const geometry_msgs::msg::PoseStamped & goal
    ) override;

private:

    /* 坐标变换缓存 */
    std::shared_ptr<tf2_ros::Buffer> buffer_;

    /* 节点相关对象 */
    nav2_util::LifecycleNode::WeakPtr node_;
    rclcpp::Logger logger_{rclcpp::get_logger("MovebotCustomPlanner")};
    rclcpp::Clock::SharedPtr clock_;

    /* 插件名称 */
    std::string name_;

    /* 全局参考坐标 map */
    std::string global_frame_;    

    /* 全局代价地图 */
    nav2_costmap_2d::Costmap2D *costmap_;
    
    /* 插值分辨率 */
    double interpolation_resolution_;
};


} // namespace movebot_custom_planner

#endif // MOVEBOT_CUSTOM_PLANNER_HPP__