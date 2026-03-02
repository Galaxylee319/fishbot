import rclpy
from rclpy.node import Node
class PersonNode(Node):
    """
    继承了ros2的特性
    """
    def __init__(self, node_name:str, name:str, age:int) -> None:
        print('PersonNode 的 __init__ 方法被调用了 ')
        super().__init__(node_name)
        self.age = age
        self.name = name
    
    def eat(self, food_name: str):
        self.get_logger().info(f"姓名：{self.name}, 今年{self.age}岁, 爱吃{food_name}")

def main():
    rclpy.init()
    node = PersonNode('python_oop_node','陆莹莹',22)
    node.eat('鱼香肉丝')
    rclpy.spin(node)
    rclpy.shutdown()