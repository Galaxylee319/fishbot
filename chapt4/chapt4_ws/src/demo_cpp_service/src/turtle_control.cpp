#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim/msg/pose.hpp"
#include "chapt4_interfaces/srv/patrol.hpp"
#include "rcl_interfaces/msg/set_parameters_result.hpp"

using SetParemetersResult = rcl_interfaces::msg::SetParametersResult;
using Patrol = chapt4_interfaces::srv::Patrol;

class TurtleController : public rclcpp::Node{
    private:
        rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr pose_subscription_;//智能共享指针
        rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr velocity_publisher_;
        double target_x_{1.0};
        double target_y_{1.0};
        double k_{1.0};
        double max_speed_{3.0};
        rclcpp::Service<Patrol>::SharedPtr patrol_server_;
        OnSetParametersCallbackHandle::SharedPtr parameters_callback_handle_;

    public:
        TurtleController() : Node("turtle_controller"){//构造函数
            //声明和获取参数初始值
            this -> declare_parameter("k", 1.0);
            this -> declare_parameter("max_speed",1.0);
            this -> get_parameter("k", k_);
            this -> get_parameter("max_speed", max_speed_);
            velocity_publisher_ = this -> create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
            pose_subscription_ = this -> create_subscription<turtlesim::msg::Pose>("/turtle1/pose", 10, std::bind(&TurtleController::on_pose_received_, this, std::placeholders::_1));
            patrol_server_ = this -> create_service<Patrol>(
                "patrol",
                [&](const std::shared_ptr<Patrol::Request> request, std::shared_ptr<Patrol::Response> response) -> void {
                    if((0 < request -> target_x && request -> target_x < 12.0f) && (0 < request -> target_y && request -> target_y <12.0f)){
                        target_x_ = request -> target_x;
                        target_y_ = request -> target_y;
                        response -> result = Patrol::Response::SUCCESS;
                    }
                    else{
                        response -> result = Patrol::Response::FALL;
                    }
                }
            );
            parameters_callback_handle_ = this -> add_on_set_parameters_callback(
                [&](const std::vector<rclcpp::Parameter> &params) -> SetParemetersResult{
                    for(auto param:params){
                        RCLCPP_INFO(this -> get_logger(), "更新参数%s值为：%f", param.get_name().c_str(),param.as_double());
                        if(param.get_name() == "k"){
                            k_ = param.as_double();
                        }
                        else if(param.get_name() == "max_speed"){
                            max_speed_ = param.as_double();
                        }
                    }
                    auto result = SetParemetersResult();
                    result.successful = true;
                    return result;
                });
        }

    private:
        void on_pose_received_(const turtlesim::msg::Pose::SharedPtr pose){
            //收到位置计算误差，发布速度指令
            auto message = geometry_msgs::msg::Twist();
            //1.记录当前位置
            double current_x = pose->x;
            double current_y = pose->y;
            RCLCPP_INFO(this->get_logger(),"当前位置 ：(x=%lf，y=%lf)", current_x, current_y);

            //2. 计算与目标之间的距离， 以及与当前海龟朝向的角度差
            double distance = std::sqrt(std::pow((target_x_ - current_x),2) + std::pow((target_y_ - current_y), 2));
            double angle = std::atan2(target_y_ - current_y, target_x_ - current_x) - pose->theta;

            //3.控制策略：距离大于0.1继续运动，角度差大于0.2则原地旋转，否则直行
            if (distance > 0.1) {
                if(fabs(angle)>0.2){
                    message.angular.z = fabs(angle);
                }
                else{
                    //通过比例控制器计算输出速度
                    message.linear.x = k_ * distance;
                }
            }

            //4.限制最大值并发布消息
            if (message.linear.x > max_speed_){
                message.linear.x = max_speed_;
            }
            velocity_publisher_ -> publish(message);
        }
};

int main(int argc, char *argv[]){
    rclcpp::init(argc,argv);
    auto node = std::make_shared<TurtleController>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}