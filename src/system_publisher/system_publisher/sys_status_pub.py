import rclpy
from rclpy.node import Node
from status_interface.msg import SystemStatus
import psutil
import platform

class SystemStatusPublisher(Node):
    def __init__(self):
        super().__init__('system_status_publisher')
        self.publisher_ = self.create_publisher(SystemStatus, 'sys_status', 10)
        timer_period = 1  # seconds
        self.timer = self.create_timer(timer_period, self.timer_callback)

    def timer_callback(self):

        memory_info = psutil.virtual_memory()
        cpu_percent = psutil.cpu_percent(interval=None)
        net_io_counters = psutil.net_io_counters()

        msg = SystemStatus()
        msg.stamp = self.get_clock().now().to_msg()
        msg.cpu_percent = cpu_percent
        msg.host_name=platform.node()
        msg.memory_total = memory_info.total/1024
        msg.memory_percent = memory_info.percent
        msg.memory_available = memory_info.available/1024
        msg.net_sent = net_io_counters.bytes_sent/1024
        msg.net_recv = net_io_counters.bytes_recv/1024


        self.publisher_.publish(msg)
        self.get_logger().info('Published system status')

def main():
    rclpy.init()
    node = SystemStatusPublisher()
    rclpy.spin(node)
    rclpy.shutdown()
