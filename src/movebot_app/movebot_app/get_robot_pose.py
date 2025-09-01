import rclpy
import math
from rclpy.node import Node
from rclpy.duration import Duration
from tf2_ros import TransformListener, Buffer
from tf_transformations import euler_from_quaternion  # 四元数转欧拉角

"""
坐标监听器
每秒钟读取一次 map -> base_footprint 之间的坐标关系
"""

class TfListener(Node):

    def __init__(self):
        super().__init__('tf_listener')
        self.buffer_ = Buffer()
        self.listener_ = TransformListener(self.buffer_, self)
        self.timer_ = self.create_timer(1.0, self.get_transform)

    def get_transform(self):
        """
        实时查询坐标关系
        """
        try:
            res = self.buffer_.lookup_transform(
                'map',
                'base_footprint',
                rclpy.time.Time(),        # 最新可用数据
                Duration(seconds=5.0)     # 等待时间
            )

            transform = res.transform
            self.get_logger().info(f'map → base_footprint 平移: {transform.translation}')
            self.get_logger().info(f'map → base_footprint 旋转四元数: {transform.rotation}')

            rotation_euler = euler_from_quaternion([
                transform.rotation.x,
                transform.rotation.y,
                transform.rotation.z,
                transform.rotation.w
            ])
            rotation_deg = tuple(math.degrees(a) for a in rotation_euler)

            self.get_logger().info(f'map → base_footprint 欧拉角(弧度): {rotation_euler}')
            self.get_logger().info(f'map → base_footprint 欧拉角(度): {rotation_deg}')

        except Exception as e:
            self.get_logger().warn(f'获取坐标变换失败: {str(e)}')


def main():
    rclpy.init()
    node = TfListener()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()
