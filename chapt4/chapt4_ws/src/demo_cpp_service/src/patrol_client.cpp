#include <cstdlib>
#include <ctime>
#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "chapt4_interfaces/srv/patrol.hpp"
#include "rcl_interfaces/msg/parameter.hpp"
#include "rcl_interfaces/msg/parameter_value.hpp"
#include "rcl_interfaces/msg/parameter_type.hpp"
#include "rcl_interfaces/srv/set_parameters.hpp"

using SetP = rcl_interfaces::srv::SetParameters;
using namespace std::chrono_literals;
using Patrol = chapt4_interfaces::srv::Patrol;

class PatrolClient : public rclcpp::Node{
private:
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Client<Patrol>::SharedPtr patrol_client_;
    // 1. 声明成员函数（关键修正）
    std::shared_ptr<SetP::Response> call_set_parameters(rcl_interfaces::msg::Parameter &parameter);

public:
    PatrolClient() : Node("patrol_client"){
        patrol_client_ = this->create_client<Patrol>("patrol");
        timer_ = this->create_wall_timer(10s, std::bind(&PatrolClient::timer_callback, this));
        srand(time(NULL));
        // 注意：此处不再定义call_set_parameters，仅初始化成员
    }

    void update_server_param_k(double k){
        auto param = rcl_interfaces::msg::Parameter();
        param.name = "k";
        auto param_value = rcl_interfaces::msg::ParameterValue();
        param_value.type = rcl_interfaces::msg::ParameterType::PARAMETER_DOUBLE;
        param_value.double_value = k;
        param.value = param_value;

        auto response = call_set_parameters(param);  // 现在可以正常调用
        if(!response){
            RCLCPP_INFO(get_logger(), "参数修改失败");
            return ;
        }
        for(auto &result : response->results){
            if(result.successful){
                RCLCPP_INFO(get_logger(), "参数k已经修改为：%f", k);
            } else {
                RCLCPP_WARN(this->get_logger(), "参数k更改失败，原因为：%s", result.reason.c_str());
            }
        }
    }

    void timer_callback(){
        while(!patrol_client_->wait_for_service(1s)){
            if(!rclcpp::ok()){
                RCLCPP_ERROR(this->get_logger(), "等待服务的过程被打断...");
                return;
            }
            RCLCPP_INFO(this->get_logger(), "等待服务端中");
        }

        auto request = std::make_shared<Patrol::Request>();
        request->target_x = rand() % 15;  // 若需要double，可改为 (rand() % 150) / 10.0
        request->target_y = rand() % 15;
        RCLCPP_INFO(this->get_logger(), "请求巡逻：(%f, %f)", request->target_x, request->target_y);

        // 修正：回调捕获this指针，避免引用生命周期问题
        patrol_client_->async_send_request(
            request,
            [this](rclcpp::Client<Patrol>::SharedFuture result_future) {
                auto response = result_future.get();
                if(response->result == Patrol::Response::SUCCESS) {
                    RCLCPP_INFO(this->get_logger(), "目标点处理成功");
                } else if(response->result == Patrol::Response::FALL) {
                    RCLCPP_INFO(this->get_logger(), "目标处理失败");
                }
            }
        );
    }
};

// 2. 在类体外定义call_set_parameters（关键修正）
std::shared_ptr<SetP::Response> PatrolClient::call_set_parameters(rcl_interfaces::msg::Parameter &parameter){
    auto param_client = this->create_client<SetP>("/turtle_controller/set_parameters");
    while(!param_client->wait_for_service(1s)){
        if(!rclcpp::ok()){
            RCLCPP_INFO(get_logger(),"等待服务的过程被打断...");
            return nullptr;  // 出错时返回空
        }
        RCLCPP_INFO(get_logger(),"等待参数设置服务端上线中...");
    }

    // 3. 修正请求对象类型大小写
    auto request = std::make_shared<SetP::Request>();
    request->parameters.push_back(parameter);

    auto future = param_client->async_send_request(request);
    // 4. 修正节点接口函数拼写
    if(rclcpp::spin_until_future_complete(this->get_node_base_interface(), future) 
        != rclcpp::FutureReturnCode::SUCCESS) {
        RCLCPP_ERROR(get_logger(), "调用参数服务失败");
        return nullptr;
    }

    return future.get();
}

int main(int argc, char **argv){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<PatrolClient>();
    node->update_server_param_k(1.5);
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}

/*
#include <cstdlib>
#include <ctime>
#include <chrono>
#include "rclcpp/rclcpp.hpp"
#include "chapt4_interfaces/srv/patrol.hpp"
#include "rcl_interfaces/msg/parameter.hpp"
#include "rcl_interfaces/msg/parameter_value.hpp"
#include "rcl_interfaces/msg/parameter_type.hpp"
#include "rcl_interfaces/srv/set_parameters.hpp"

using SetP = rcl_interfaces::srv::SetParameters;
using namespace std::chrono_literals;
using Patrol = chapt4_interfaces::srv::Patrol;
class PatrolClient : public rclcpp::Node{
    private:
        rclcpp::TimerBase::SharedPtr timer_;
        rclcpp::Client<Patrol>::SharedPtr patrol_client_;
    public:
        PatrolClient() : Node("patrol_client"){
            patrol_client_ = this -> create_client<Patrol>("patrol");
            timer_ = this -> create_wall_timer(10s, std::bind(&PatrolClient::timer_callback, this));
            srand(time(NULL));
            std::shared_ptr<SetP::Response> call_set_parameters(rcl_interfaces::msg::Parameter &parameter){
                //1.创建客户端等待服务上线
                auto param_client = this -> create_client<SetP>("/turtle_controller/set_parameters");
                while(!param_client -> wait_for_service(std::chrono::seconds(1))){
                    if(!rclcpp::ok()){
                        RCLCPP_INFO(get_logger(),"等待服务的过程被打断...");
                    }
                    RCLCPP_INFO(get_logger(),"等待参数设置服务端上线中...");
                }
                //2.创建请求对象
                auto request = std::make_shared<setP::request>();
                request->parameters.push_back(parameter);
                //3.异步调用、等待并返回相应结果
                auto future = param_client->async_send_request(request);
                rclcpp::spin_until_future_complete(this->get_note_base_interface(),future);
                auto response = future.get();
                return response;
            }
        }
        void update_server_param_k(double k){
            //1.创建一个参数对象
            auto param = rcl_interfaces::msg::Parameter();
            param.name = "k";
            //2.创建参数对象并赋值
            auto param_value = rcl_interfaces::msg::ParameterValue();
            param_value.type = rcl_interfaces::msg::ParameterType::PARAMETER_DOUBLE;
            param_value.double_value = k;
            param.value = param_value;
            //3.请求更新参数并处理
            auto response = call_set_parameters(param);
            if(response == nullptr){
                RCLCPP_INFO(get_logger(), "参数修改失败");
                return ;
            }
            else{
                for(auto result:response->results){
                    if(result.successful){
                        RCLCPP_INFO(get_logger(), "参数k已经修改为：%f", k);
                    }
                    else{
                        RCLCPP_WARN(this->get_logger(), "参数k更改失败，原因为：%s", result.reason.c_str());
                    }
                }
            }
        }
        void timer_callback(){
           //TODO 生成随机目标点，请求服务端
            //等待服务端上线
            while(!patrol_client_ -> wait_for_service(std::chrono::seconds(1))){
                //等待时检测rclcpp的状态
                if(!rclcpp::ok()){
                    RCLCPP_ERROR(this -> get_logger(), "等待服务的过程被打断...");
                    return;
                }
                RCLCPP_INFO(this -> get_logger(), "等待服务端中");
            }
            //请求构建对象
            auto request = std::make_shared<Patrol::Request>();
            request -> target_x = rand() % 15;
            request -> target_y = rand() % 15;
            RCLCPP_INFO(this -> get_logger(), "请求巡逻：(%f, %f)", request -> target_x, request -> target_y);
            //发送异步请求，然后等待返回，返回时调用回调函数
            patrol_client_ -> async_send_request(
                request,
                [&](rclcpp::Client<Patrol>::SharedFuture result_future) -> void {
                    auto response = result_future.get();
                    if(response->result == Patrol::Response::SUCCESS) {
                        RCLCPP_INFO(this -> get_logger(), "目标点处理成功");
                    }
                    else if(response -> result == Patrol::Response::FALL) {
                        RCLCPP_INFO(this -> get_logger(), "目标处理失败");
                    }
                }
            );
        }
};
int main(int argc, char **argv){
    rclcpp::init(argc, argv);
    auto node = std::make_shared<PatrolClient>();
    node -> update_server_param_k(1.5);
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}*/