from demo_python_pkg.python_oop_node import PersonNode
class writeNode(PersonNode):
    """
    类的继承使用示例
    """
    def __init__(self, name:str, age:int, book:str) -> None:
        super().__init__(name, age)
        print('write_node 的节点的 __init__ 方法被调用了')
        self.book = book
        
    def introduction(self):
        print(f"我的名字是{self.name}, 今年{self.age}岁, 我的身份是一名作家, 代表作是{self.book}")

def main():
    node = writeNode('李华', 25, '《我的奋斗 -- 李华自传》')
    node.introduction()
