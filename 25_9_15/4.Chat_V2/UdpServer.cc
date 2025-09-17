#include <iostream>
#include <memory>
#include <functional>
#include "UdpServer.hpp"
#include "Route.hpp"
#include "InetAddr.hpp"
#include "ThreadPool.hpp"
#include "Cond.hpp"

using namespace threadpool;
using task_t = std::function<void()>;

// ./udpserver port
int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " port" << std::endl;
        return 1;
    }
    uint16_t port = (uint16_t)std::stoi(argv[1]);

    // 1.创建路由对象
    Route route;

    // 2.创建线程池
    ThreadPool<task_t> *tp = ThreadPool<task_t>::GetInstance();

    // 3.创建服务端
    std::unique_ptr<UdpServer> udpserver = std::make_unique<UdpServer>(
        port, [&route, tp](int sockfd, std::string data, InetAddr inetaddr)
        {
            task_t t = std::bind(&Route::MessageRoute,&route,sockfd,data,inetaddr);
            tp->EnQueue(t); });

    // 4.启动服务端
    udpserver->Init();
    udpserver->Start();

    return 0;
}