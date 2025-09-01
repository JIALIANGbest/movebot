/**
 * @file nav_robot_to_pose.cpp
 * @author JayLiang
 * @date 2025-08-20
 * @description 发布坐标 -> 单点导航
 * @copyright Copyright (c) 2025 JayLiang
 */

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rclcpp_action/client_goal_handle.hpp"
#include "nav2_msgs/action/navigate_to_pose.hpp"


class NavRobotToPose: public rclcpp::Node
{
public:

    using Nav2PoseAction = nav2_msgs::action::NavigateToPose;
    using GoalHandle = rclcpp_action::ClientGoalHandle<Nav2PoseAction>;

    NavRobotToPose();
    ~NavRobotToPose() = default;

    /**
     * @brief 发送目标
    */
    void send_goal();

private:

    /* 动作客户端 */
    rclcpp_action::Client<Nav2PoseAction>::SharedPtr client_;

    /**
     * @brief 处理反馈
    */
    void feedback_callback(GoalHandle::SharedPtr goal_handle, const std::shared_ptr<const Nav2PoseAction::Feedback> feedback);

    /**
     * @brief 处理结果
    */
    void result_callback(const GoalHandle::WrappedResult& res);

    /**
     * @brief 目标响应
    */
    void response_goal_callback(GoalHandle::SharedPtr goal_handle);

};

NavRobotToPose::NavRobotToPose(): Node("NavRobot2Pose")
{
    client_ = rclcpp_action::create_client<Nav2PoseAction>(this, "navigate_to_pose");
}

void NavRobotToPose::send_goal()
{
    /* 等待服务可用 */
    if (!client_->wait_for_action_server(std::chrono::seconds(10)))
    {
        RCLCPP_ERROR(this->get_logger(), "Timeout for waiting action server available.");
        return;
    }
    
    /* 设置动作回调选项 */
    auto goal_option = rclcpp_action::Client<Nav2PoseAction>::SendGoalOptions();
    goal_option.feedback_callback = [this] (GoalHandle::SharedPtr goal_handle, 
            const std::shared_ptr<const Nav2PoseAction::Feedback> feedback)
            {
                this->feedback_callback(goal_handle, feedback);
            };
    goal_option.goal_response_callback = [this] (GoalHandle::SharedPtr goal_handle)
            {
                this->response_goal_callback(goal_handle);
            };
    goal_option.result_callback = [this](const GoalHandle::WrappedResult& res)
            {
                this->result_callback(res);
            };
    
    /* 目标位置 */
    auto goal_msg = Nav2PoseAction::Goal();
    goal_msg.pose.header.frame_id = "map";
    goal_msg.pose.pose.position.x = 3.0;
    goal_msg.pose.pose.position.y = 1.0;
    goal_msg.pose.pose.position.z = 0.0;
    
    /* 发送目标 */
    this->client_->async_send_goal(goal_msg, goal_option);
}

void NavRobotToPose::feedback_callback(GoalHandle::SharedPtr goal_handle, 
        const std::shared_ptr<const Nav2PoseAction::Feedback> feedback)
{
    (void)goal_handle;
    /* 处理反馈数据，输出机器人当前位姿 */
    RCLCPP_INFO(this->get_logger(), 
                "Position: x: %f, y: %f, z: %f", 
                feedback->current_pose.pose.position.x,
                feedback->current_pose.pose.position.y,
                feedback->current_pose.pose.position.z
    );
    RCLCPP_INFO(this->get_logger(), 
                "Orientation(quaternion): x: %f, y: %f, z: %f, w: %f",
                feedback->current_pose.pose.orientation.x,
                feedback->current_pose.pose.orientation.y,
                feedback->current_pose.pose.orientation.z,
                feedback->current_pose.pose.orientation.w
    );
}

void NavRobotToPose::result_callback(const GoalHandle::WrappedResult& res)
{
    switch (res.code)
    {
    case rclcpp_action::ResultCode::SUCCEEDED:
        RCLCPP_INFO(this->get_logger(),"Navigate robot to goal succeeded!");
        break;
    case rclcpp_action::ResultCode::ABORTED:
        RCLCPP_ERROR(this->get_logger(), "Navigate failed, action aborted!");
        break;
    case rclcpp_action::ResultCode::CANCELED:
        RCLCPP_ERROR(this->get_logger(), "Navigate failed, action candeled!");
        break;
    case rclcpp_action::ResultCode::UNKNOWN:
        RCLCPP_ERROR(this->get_logger(), "Navigate failed, result code unknown!");
        break;

    default:
        break;
    }
    rclcpp::shutdown();
}

void NavRobotToPose::response_goal_callback(GoalHandle::SharedPtr goal_handle)
{
    if (!goal_handle)
    {
        RCLCPP_ERROR(this->get_logger(), "Server rejected goal!");
        return;
    }
    RCLCPP_INFO(this->get_logger(), "Client: Server accepted goal, waiting for result!");   
}

int main(int argc, char const *argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<NavRobotToPose>();
    node->send_goal();

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}