import rclpy
from geometry_msgs.msg import PoseStamped
from nav2_simple_commander.robot_navigator import BasicNavigator, TaskResult
from rclpy.duration import Duration
import rclpy.duration
import rclpy.subscription
import rclpy.time
from tf2_ros import TransformListener, Buffer
from tf_transformations import quaternion_from_euler  # 四元数<=>欧拉角
from sensor_msgs.msg import Image
from cv_bridge import CvBridge
import cv2
from movebot_interfaces.srv import SpeachText

"""
1. 机器人巡航控制
2. 深度相机照片保存
"""

class MovebotControlNode(BasicNavigator):

    def __init__(self, node_name="NovebotControlNode"):
        super().__init__(node_name)

        # 机器人导航点和初始位置配置
        self.declare_parameter("initial_point", [0.0, 0.0, 0.0])
        self.declare_parameter("target_points", [0.0, 0.0, 0.0, 1.0, 2.0, 1.57])
        self.initial_point_ = self.get_parameter("initial_point").value
        self.target_points_ = self.get_parameter("target_points").value

        # 通过transformListener监听当前坐标
        self.buffer_ = Buffer()
        self.listener_ = TransformListener(self.buffer_, self)

        # 图像数据相关
        self.declare_parameter("image_save_path", "")
        self.image_save_path_ = self.get_parameter("image_save_path").value
        self.cv_bridge_ = CvBridge()
        self.latest_image_ = None
        self.image_sub_ = self.create_subscription(
            Image, "/camera_sensor/image_raw", self.image_callback, 10
        )

        # 语音播报相关
        self.speaker_client_ = self.create_client(SpeachText, 'MovebotSpeakerService')

    def voice_broadcast(self, text):
        """
        :param text: 语音内容
        """
        while not self.speaker_client_.wait_for_service(timeout_sec=1.0):
            self.get_logger().info('等待语音播报服务上线...')
        request = SpeachText.Request()
        request.msg=text
        future = self.speaker_client_.call_async(request=request)
        rclpy.spin_until_future_complete(self, future=future)

        if future.result() is not None:
            result = future.result().result
            if result:
                self.get_logger().info(f'语音合成成功：{text}')
            else:
                self.get_logger().warn(f'语音合成失败：{text}')
        else:
            self.get_logger().warn('语音合成服务请求失败')



    def save_image(self):
        """
        保存图像数据
        """
        if self.latest_image_ is not None:
            pose = self.get_cur_pose()
            cv_image = self.cv_bridge_.imgmsg_to_cv2(self.latest_image_)
            cv2.imwrite(
                f"{self.image_save_path_}image{pose.translation.x:3.2f}_{pose.translation.y:3.2f}.png",
                cv_image,
            )

    def image_callback(self, msg):
        """
        图像数据订阅回调
        :param msg: 图像话题消息 sensor_msgs->msg->Image
        """
        self.latest_image_ = msg

    def calculate_pose(self, x, y, yaw):
        """
        :param x/y: 标点的x和y坐标
        :param yaw:
        :return: PoseStamped对象
        """
        pose = PoseStamped()
        pose.header.frame_id = "map"
        pose.pose.position.x = x
        pose.pose.position.y = y
        quaternion = quaternion_from_euler(0, 0, yaw)
        pose.pose.orientation.x = quaternion[0]
        pose.pose.orientation.y = quaternion[1]
        pose.pose.orientation.z = quaternion[2]
        pose.pose.orientation.w = quaternion[3]
        return pose

    def set_init_pose(self):
        """
        初始化机器人的位置
        """
        self.initial_point_ = self.get_parameter("initial_point").value
        self.setInitialPose(
            self.calculate_pose(
                self.initial_point_[0], self.initial_point_[1], self.initial_point_[2]
            )
        )
        self.waitUntilNav2Active()

    def nav_to_pose(self, target_pose):
        """
        导航机器人到目标位置
        :param target_pose: PoseStamped位置对象
        """
        self.waitUntilNav2Active()
        res = self.goToPose(target_pose)
        while not self.isTaskComplete():
            feedback = self.getFeedback()
            if feedback:
                self.get_logger().info(
                    f"预计: {Duration.from_msg(feedback.estimated_time_remaining).nanoseconds / 1e9} s 后到达"
                )

        task_result = self.getResult()
        if task_result == TaskResult.SUCCEEDED:
            self.get_logger().info("导航到目标点成功")
        elif task_result == TaskResult.CANCELED:
            self.get_logger().warn("导航到目标取消")
        elif task_result == TaskResult.FAILED:
            self.get_logger().error("导航到目标失败")
        else:
            self.get_logger().error("返回状态无效")

    def get_cur_pose(self):
        """
        获取机器人当前位置
        :return: Transform
        """
        while rclpy.ok():
            try:
                tf = self.buffer_.lookup_transform(
                    "map",
                    "base_footprint",
                    rclpy.time.Time(seconds=0),
                    rclpy.duration.Duration(seconds=1.0),
                )
                transform = tf.transform
                self.get_logger().info(f"机器人位置: {transform.translation}")
                return transform
            except Exception as e:
                self.get_logger().warn(f"获取坐标变化失败，原因: {str(e)}")

    def get_target_points(self):
        """
        获取所有目标点
        :return: 返回所有的目标点 [[x,y,yaw],[],...]
        """
        points = []
        self.target_points_ = self.get_parameter("target_points").value
        for index in range(int(len(self.target_points_) / 3)):
            x = self.target_points_[index * 3]
            y = self.target_points_[index * 3 + 1]
            yaw = self.target_points_[index * 3 + 2]
            points.append([x, y, yaw])
            self.get_logger().info(f"获取目标点: {index} -> {x}, {y}, {yaw}")

        return points


def main():
    rclpy.init()

    node = MovebotControlNode(node_name="MovebotController")
    node.set_init_pose()
    while rclpy.ok():
        target_points = node.get_target_points()
        for point in target_points:
            x,y,yaw = point[0], point[1], point[2]
            node.nav_to_pose(node.calculate_pose(x,y,yaw))
            node.voice_broadcast(f'到达目标：{x}, {y}，准备记录图像信息...')
            node.save_image()

    rclpy.shutdown()


if __name__ == "__main__":
    main()
