/**
 * @file movebot_control_node.cpp
 * @author JayLiang
 * @date 2025-08-23
 * @description movebot机器人巡检控制节点 :
 *             1. 机器人位姿初始化
 *             2. 读取目标点参数并导航
 *             3. 拍照记录存档 - 相机输出话题：/camera_sensor/image_raw
 * @copyright Copyright (c) 2025 JayLiang
 */

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "sensor_msgs/msg/image.hpp"

class MovebotControlNode : public rclcpp::Node
{

public:
    using Ros2ImageMsg = sensor_msgs::msg::Image;

    MovebotControlNode(/* args */);
    ~MovebotControlNode() = default;

private:
    /* 图像数据订阅者 */
    rclcpp::Subscription<Ros2ImageMsg>::SharedPtr image_sub_;
};

MovebotControlNode::MovebotControlNode(/* args */) : Node("MovebotControlNode")
{
}

MovebotControlNode::~MovebotControlNode()
{
}

int main(int argc, char const *argv[])
{

    return 0;
}