import rclpy
from rclpy.node import Node
from movebot_interfaces.srv import SpeachText
import espeakng

class SpeakerServer(Node):

    def __init__(self, node_name='SpeakerNode'):
        super().__init__(node_name=node_name)
        self.server_ = self.create_service(SpeachText, 'MovebotSpeakerService', self.speak_service_callback)
        self.speaker = espeakng.ESpeakNG()
        self.speaker.voice = 'zh'
    
    def speak_service_callback(self, request, response):
        """语音服务请求回调，语音播报

        Args:
            request (_type_): 请求体
            response (_type_): 响应体
        """
        self.get_logger().info(f'即将播报：{request.msg}')
        self.speaker.say(request.msg)
        response.result = True
        return response

def main(args=None):
    rclpy.init(args=args)

    node = SpeakerServer()
    rclpy.spin(node=node)

    rclpy.shutdown()
