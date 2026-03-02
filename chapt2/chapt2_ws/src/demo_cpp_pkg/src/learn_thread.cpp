#include <iostream>
#include <thread>
#include <chrono>
#include <functional>
#include <cpp-httplib/httplib.h>

class Download{
    public:
        void download(const std::string &host, const std::string &path, const std::function<void(const std::string &, const std::string &)> &callback){
            std::cout << "线程ID：" << std::this_thread::get_id() << std::endl;
            httplib::Client client(host);
            auto response = client.Get(path);
            if(response && response->status == 200){
                callback(path, response->body);
            }
        }
        void start_download(const std::string &host, const std::string &path, const std::function<void(const std::string &, const std::string &)> &callback){
            auto download_fun = std::bind(&Download::download, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);
            std::thread download_thread(download_fun, host, path, callback);
            download_thread.detach();
        }
};

int main(int argc, char **argv){
    (void)argc;
    (void)argv;
    Download download;
    auto download_finish_callback = [](const std::string &path, const std::string &result)->void{
        std::cout << "下载完成" << path << "共：" << result.length() << "字，内容为：" << result.substr(0,16) << std::endl;
    };
    download.start_download("http://localhost:8000", "/novel1.txt", download_finish_callback);
    download.start_download("http://localhost:8000", "/novel2.txt", download_finish_callback);
    download.start_download("http://localhost:8000", "/novel3.txt", download_finish_callback);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 *10));
    return 0;
}
/*
// 导入标准输入输出库（用于打印文字到屏幕）
#include <iostream>
// 导入C++多线程库（用于创建多个同时运行的任务）
#include <thread>
// 导入时间库（用于让程序暂停一段时间）
#include <chrono>
// 导入函数对象库（用于定义"回调函数"这种特殊函数）
#include <functional>
// 导入一个轻量级的HTTP库（用于发送网络请求，需要单独安装）
#include <cpp-httplib/httplib.h>

// 定义一个"下载器"类（类可以理解为封装了相关功能的"工具包"）
class Download{
public:
    // 成员函数：实际执行下载的逻辑（核心下载代码）
    // 参数说明：
    // host：服务器地址（比如"http://localhost:8000"，就是我们要下载文件的服务器）
    // path：要下载的文件路径（比如"/novel1.txt"，服务器上这个路径对应的文件）
    // callback：下载完成后要执行的函数（比如下载完后打印结果，这个函数提前定义好）
    void download(const std::string &host, const std::string &path, const std::function<void(const std::string &, const std::string &)> &callback){
        // 打印当前执行这个函数的线程ID（线程可以理解为"同时运行的任务"，每个任务有唯一ID）
        std::cout << "线程ID：" << std::this_thread::get_id() << std::endl;
        
        // 创建一个HTTP客户端（类似浏览器的功能，用来连接服务器并请求文件）
        httplib::Client client(host);
        
        // 用客户端向服务器发送GET请求，获取path对应的文件（比如请求"/novel1.txt"）
        // 这里的response是"响应结果"，里面包含服务器返回的内容
        auto response = client.Get(path);
        
        // 检查请求是否成功：response不为空（服务器有回应），且状态码是200（200是HTTP协议中"成功"的意思）
        if(response && response->status == 200){
            // 如果成功，调用提前定义的回调函数，把文件路径和下载到的内容传过去
            callback(path, response->body);
        }
    }

    // 成员函数：启动异步下载（创建新线程来执行下载，不耽误主线程做其他事）
    // 参数和上面的download函数一样，作用是"安排"下载任务，而不是直接执行
    void start_download(const std::string &host, const std::string &path, const std::function<void(const std::string &, const std::string &)> &callback){
        // 绑定download函数：因为download是类的成员函数，需要用bind把它和当前对象（this）关联起来
        // 简单说就是"告诉程序，等下要执行的是这个对象的download函数"
        // placeholders是"占位符"，表示这些参数等下会传入实际值
        auto download_fun = std::bind(&Download::download, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);
        
        // 创建一个新线程（新的任务），让这个线程执行刚才绑定好的download_fun
        // 同时传入实际参数：host（服务器地址）、path（文件路径）、callback（完成后执行的函数）
        std::thread download_thread(download_fun, host, path, callback);
        
        // 线程分离：让这个新线程独立运行，不用等主线程指挥（如果不分离，程序可能会崩溃）
        download_thread.detach();
    }
};

// 程序入口函数（所有C++程序都从main开始执行）
int main(int argc, char **argv){
    // 忽略命令行参数（暂时用不到，加这句是为了避免编译器警告）
    (void)argc;
    (void)argv;
    
    // 创建一个Download类的对象（可以理解为"实例化一个下载器工具"）
    Download download;
    
    // 定义一个"下载完成后的回调函数"（用lambda表达式，就是临时写一个简单函数）
    // 作用：当文件下载完成后，自动执行这个函数，打印下载结果
    // 参数：path是文件路径，result是下载到的内容
    auto download_finish_callback = [](const std::string &path, const std::string &result)->void{
        // 打印信息：文件路径、内容长度（多少个字）、前16个字的内容
        std::cout << "下载完成" << path << "共：" << result.length() << "字，内容为：" << result.substr(0,16) << std::endl;
    };
    
    // 用下载器启动第一个下载任务：从"http://localhost:8000"下载"/novel1.txt"
    // 下载完后执行上面定义的回调函数
    download.start_download("http://localhost:8000", "/novel1.txt", download_finish_callback);
    // 启动第二个下载任务：下载"/novel2.txt"
    download.start_download("http://localhost:8000", "/novel2.txt", download_finish_callback);
    // 启动第三个下载任务：下载"/novel3.txt"
    download.start_download("http://localhost:8000", "/novel3.txt", download_finish_callback);
    
    // 主线程暂停10秒（1000*10毫秒）：因为上面的下载任务是在新线程中运行的
    // 如果主线程不等就结束，整个程序会关闭，下载线程可能来不及完成
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 *10));
    
    // 程序正常结束
    return 0;
}

*/