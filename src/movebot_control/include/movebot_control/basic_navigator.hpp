#ifndef BASIC_NAVIGATOR_H
#define BASIC_NAVIGATOR_H

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "geometry_msgs/msg/pose_with_covariance_stamped.hpp"
#include "nav2_msgs/action/navigate_to_pose.hpp"

class BasicNavigator : public rclcpp::Node
{

public:
    using PoseWithCovarianceStamped = geometry_msgs::msg::PoseWithCovarianceStamped;
    using Nav2PoseAction = nav2_msgs::action::NavigateToPose;
    using Nav2PoseGoalHandle = rclcpp_action::ClientGoalHandle<Nav2PoseAction>;

    BasicNavigator(const std::string node_name);
    ~BasicNavigator() = default;

private:
    /* amcl初始位置相关 */
    rclcpp::Subscription<PoseWithCovarianceStamped>::SharedPtr init_pose_sub_;
    rclcpp::Publisher<PoseWithCovarianceStamped>::SharedPtr init_pose_pub_;

    /* 单点导航动作相关 */
    rclcpp_action::Client<Nav2PoseAction>::SharedPtr nav2_pose_client_;
    std::shared_ptr<Nav2PoseAction::Feedback> nav2_pose_feedback_;
};

BasicNavigator::BasicNavigator(const std::string node_name) : Node(node_name)
{
}

#endif