/**
 * @file init_robot_pose.cpp
 * @author JayLiang
 * @date 2025-08-20
 * @description 通过调用amcl和bt_navigator的节点状态来判断nav2是否激活
 * @copyright Copyright (c) 2025 JayLiang
 */

#include "rclcpp/rclcpp.hpp"
#include "lifecycle_msgs/srv/get_state.hpp"
#include "lifecycle_msgs/msg/state.hpp"
#include "geometry_msgs/msg/pose_with_covariance_stamped.hpp"

using Nav2State = lifecycle_msgs::msg::State;
using Nav2StateSrv = lifecycle_msgs::srv::GetState;
using PoseInfo = geometry_msgs::msg::PoseWithCovarianceStamped;

class InitRobotPose: public rclcpp::Node
{
private:
    
    /* amcl节点状态查询client */
    rclcpp::Client<Nav2StateSrv>::SharedPtr    client_;
    
    /* amcl状态查询定时器 */
    rclcpp::TimerBase::SharedPtr            timer_;

    /* 初始位置消息发布者 */
    rclcpp::Publisher<PoseInfo>::SharedPtr  pub_;

    Nav2StateSrv::Request::SharedPtr           req_;

    void get_amcl_state_cb();

    void pub_init_pose();

public:
    InitRobotPose(/* args */);
    ~InitRobotPose() = default;
};

InitRobotPose::InitRobotPose(/* args */): Node("InitRobotPose")
{
    client_ = this->create_client<Nav2StateSrv> ("/amcl/get_state");

    auto start = this->now();
    /* 等待服务启动 */
    while (!client_->wait_for_service(std::chrono::seconds(1)))
    {
        if (!rclcpp::ok())
        {
            RCLCPP_INFO(this->get_logger(), "rclcpp state error!");
            throw std::runtime_error("rclcpp state error!");
        }

        if ((this->now() - start).seconds() > 10.0)
        {
            throw std::runtime_error("Timeout waiting for /amcl/get_state service.");
        }

        RCLCPP_INFO(this->get_logger(), "Waiting for state service start...");
    }
    
    pub_ = this->create_publisher<PoseInfo>("initialpose", 10);
    req_ = std::make_shared<Nav2StateSrv::Request>();
    timer_ = this->create_wall_timer(std::chrono::milliseconds(500), 
                                        [this]() { this->get_amcl_state_cb();});


}

void InitRobotPose::get_amcl_state_cb()
{
    if (!client_->service_is_ready())
    {
        RCLCPP_ERROR(this->get_logger(), "Service is not ready!");
        return;
    }

    auto resp_callback = [this](rclcpp::Client<Nav2StateSrv>::SharedFuture future)
    {
        try
        {
            auto res = future.get();
            if (res.get()->current_state.id == Nav2State::PRIMARY_STATE_ACTIVE)
            {
                this->pub_init_pose();                
                rclcpp::sleep_for(std::chrono::milliseconds(100));
                rclcpp::shutdown();
            }
        }
        catch(const std::exception& e)
        {
            RCLCPP_ERROR(this->get_logger(), "Service call failed: %s", e.what());
        }
    };

    client_->async_send_request(req_, resp_callback);
}

void InitRobotPose::pub_init_pose()
{
    PoseInfo init_pose;
    init_pose.header.stamp = this->now();
    init_pose.header.frame_id = "map";
    init_pose.pose.pose.position.x = 0.0;
    init_pose.pose.pose.position.y = 0.0;
    init_pose.pose.pose.orientation.w = 1.0;

    pub_->publish(init_pose);
    RCLCPP_INFO(this->get_logger(), "Published init pose to initialPose");
}

int main(int argc, char const *argv[])
{
    rclcpp::init(argc, argv);
    
    auto node = std::make_shared<InitRobotPose>();
    
    rclcpp::spin(node);
    
    return 0;
}