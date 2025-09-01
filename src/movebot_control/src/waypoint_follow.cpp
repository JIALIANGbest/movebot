/**
 * @file nav_robot_through_poses.cpp
 * @author JayLiang
 * @date 2025-08-21
 * @description 发送路点导航
 * @copyright Copyright (c) 2025 JayLiang
 */

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "nav2_msgs/action/follow_waypoints.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"

class WaypointFollow : public rclcpp::Node
{
public:
    using FollowWaypointsAction = nav2_msgs::action::FollowWaypoints;
    using GeometryPose = geometry_msgs::msg::PoseStamped;
    using GoalHandle = rclcpp_action::Client<FollowWaypointsAction>::GoalHandle;

    WaypointFollow();

    ~WaypointFollow() = default;

    /**
     * @brief 目标发送
     */
    void send_goal();

private:
    rclcpp_action::Client<FollowWaypointsAction>::SharedPtr client_;

    /**
     * @brief 反馈处理回调
     * @param goal_handle 目标动作管理句柄
     * @param feedback    服务端反馈
     */
    void feedback_callback(GoalHandle::SharedPtr goal_handle,
                           const std::shared_ptr<const FollowWaypointsAction::Feedback> feedback);

    /**
     * @brief 目标发送结果回调处理
     * @param goal_handle 客户端目标的动作管理句柄
     */
    void response_goal_callback(GoalHandle::SharedPtr goal_handle);

    /**
     * @brief 动作结果处理回调
     * @param result 执行结果
     */
    void result_callback(const GoalHandle::WrappedResult &result);
};

WaypointFollow::WaypointFollow() : Node("NavThroughPoses")
{
    client_ = rclcpp_action::create_client<FollowWaypointsAction>(this, "follow_waypoints");
}

void WaypointFollow::send_goal()
{
    /* 等待动作服务端 */
    if (!client_->wait_for_action_server(std::chrono::seconds(10)))
    {
        RCLCPP_ERROR(this->get_logger(), "Timeout waiting for action server.");
        return;
    }

    /* 目标响应回调处理设置 */
    auto goal_option = rclcpp_action::Client<FollowWaypointsAction>::SendGoalOptions();
    goal_option.feedback_callback = [this](GoalHandle::SharedPtr goal_handle,
                                           const std::shared_ptr<const FollowWaypointsAction::Feedback> feedback)
    {
        this->feedback_callback(goal_handle, feedback);
    };
    goal_option.goal_response_callback = [this](GoalHandle::SharedPtr goal_handle)
    {
        this->response_goal_callback(goal_handle);
    };
    goal_option.result_callback = [this](const GoalHandle::WrappedResult &result)
    {
        this->result_callback(result);
    };

    /* 目标构建 */
    auto goal_msg = FollowWaypointsAction::Goal();
    GeometryPose pose1;
    pose1.header.frame_id = "map";
    pose1.header.stamp = this->now();
    pose1.pose.position.x = 2.0;
    pose1.pose.position.y = 1.0;
    pose1.pose.orientation.w = 1.0;
    goal_msg.poses.push_back(pose1);

    GeometryPose pose2;
    pose2.header.frame_id = "map";
    pose2.header.stamp = this->now();
    pose2.pose.position.x = 4.0;
    pose2.pose.position.y = -1.0;
    pose2.pose.orientation.w = 1.0;
    goal_msg.poses.push_back(pose2);

    GeometryPose pose3;
    pose3.header.frame_id = "map";
    pose3.header.stamp = this->now();
    pose3.pose.position.x = -4.0;
    pose3.pose.position.y = -1.0;
    pose3.pose.orientation.w = 1.0;
    goal_msg.poses.push_back(pose3);

    client_->async_send_goal(goal_msg, goal_option);
    RCLCPP_INFO(this->get_logger(), "Send goal to server, waiting for feedback.");
}

void WaypointFollow::feedback_callback(GoalHandle::SharedPtr goal_handle,
                                       const std::shared_ptr<const FollowWaypointsAction::Feedback> feedback)
{
    (void)goal_handle;
    RCLCPP_INFO(this->get_logger(), "Current point: %d", feedback->current_waypoint);
}

void WaypointFollow::response_goal_callback(GoalHandle::SharedPtr goal_handle)
{
    if (!goal_handle)
    {
        RCLCPP_ERROR(this->get_logger(), "Server rejected goal!");
        return;
    }
    RCLCPP_INFO(this->get_logger(), "Goal accepted!");
}

void WaypointFollow::result_callback(const GoalHandle::WrappedResult &result)
{
    switch (result.code)
    {
    case rclcpp_action::ResultCode::SUCCEEDED:
        RCLCPP_INFO(this->get_logger(), "Executed succeeded, Missed points num: %ld", result.result->missed_waypoints.size());
        break;

    default:
        RCLCPP_ERROR(this->get_logger(), "Goal failed!");
        break;
    }
    rclcpp::shutdown();
}

int main(int argc, char const *argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<WaypointFollow>();
    node->send_goal();
    rclcpp::spin(node);

    rclcpp::shutdown();
    return 0;
}