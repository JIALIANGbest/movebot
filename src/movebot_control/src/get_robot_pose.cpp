/**
 * @file get_robot_pose.cpp
 * @author JayLiang
 * @date 2025-08-20
 * @description 通过tf_listener + buffer 获取 map -> base_footprint的坐标变换（机器人的位置）
 * @copyright Copyright (c) 2025 JayLiang
 */

#include "rclcpp/rclcpp.hpp"
#include "tf2/utils.hpp"
#include "tf2_ros/transform_listener.h"
#include "tf2_ros/buffer.h"
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"  /* 提供消息接口 */
#include "tf2/LinearMath/Quaternion.hpp"            /* 四元数 Quaternion类*/

class GetRobotPose: public rclcpp::Node
{
private:
    
    /* 坐标变换监听器，监听 tf 和 tf_static话题并缓存到buffer中 */
    std::shared_ptr<tf2_ros::TransformListener>         listener_;

    rclcpp::TimerBase::SharedPtr                        timer_;

    /* 用于listener缓存坐标数据 */
    tf2_ros::Buffer::SharedPtr                          buffer_;

    /**
     * @brief 获取坐标变换
    */
    void get_transform();

public:
    GetRobotPose(/* args */);
    ~GetRobotPose() = default;
};

GetRobotPose::GetRobotPose(): Node("GetRobotPose")
{
    buffer_ = std::make_shared<tf2_ros::Buffer> (this->get_clock());

    listener_ = std::make_shared<tf2_ros::TransformListener> (*buffer_, this);

    timer_ = this->create_wall_timer(
        std::chrono::milliseconds(1000), [this]() { this->get_transform(); }
    );
}

void GetRobotPose::get_transform()
{
    try
    {
        auto res = this->buffer_->lookupTransform(
            "map",
            "base_footprint",
            rclcpp::Time(0) /* 永远获取最新的坐标数据 */
        );
        
        auto translation = res.transform.translation;
        auto rotation = res.transform.rotation;

        /* 将四元数转为欧拉角 */
        double yaw, pitch, roll;
        tf2::getEulerYPR(rotation, yaw, pitch, roll);

        RCLCPP_INFO(this->get_logger(), 
            "Robot pose is: x: %f, y: %f, z: %f",
            translation.x,
            translation.y,
            translation.z
        );
        RCLCPP_INFO(this->get_logger(),
            "Robot rotation EulerYPR: yaw: %f, pitch: %f, roll: %f",
            yaw, pitch, roll
        );
        RCLCPP_INFO(this->get_logger(),
            "Robot rotation Quaternions is: x: %f, y: %f, z: %f, w: %f",
            rotation.x,
            rotation.y,
            rotation.z,
            rotation.w
        );
    }
    catch(const std::exception& e)
    {
        RCLCPP_ERROR(this->get_logger(), "Get transform failed: %s", e.what());
    }
    
}


int main(int argc, char const *argv[])
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<GetRobotPose>();
    rclcpp::spin(node);

    rclcpp::shutdown();
    return 0;
}