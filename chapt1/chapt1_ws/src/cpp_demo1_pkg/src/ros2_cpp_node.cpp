#include "rclcpp/rclcpp.hpp"
using namespace rclcpp;
int main(int argc,char **argv){
    init(argc, argv);
    auto node = std::make_shared<Node>("cpp_node");
    RCLCPP_INFO(node->get_logger(),"你好 C++ 节点 !\n ");
    RCLCPP_INFO(node->get_logger(),"这是一条测试信息 ! ");
    spin(node);
    shutdown();
    return 0;
}