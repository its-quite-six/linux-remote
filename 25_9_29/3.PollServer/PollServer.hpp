#pragma once

// #include <sys/select.h>
#include <sys/poll.h>
#include <memory>
#include "Socket.hpp"
#include "Log.hpp"
#include "InetAddr.hpp"
#include "Common.hpp"

using namespace LogModule;
using namespace SocketModule;

class PollServer
{
    static const int size = 128;
    static const int defaultfd = -1;

public:
    PollServer(const InetAddr &addr)
        : _listensock(std::make_unique<TCPSocket>(addr, Type::SERVER)),
          _isrunning(false)
    {
        // 初始化辅助数组
        for (int i = 0; i < size; i++)
        {
            _rfds[i].fd = defaultfd;
            _rfds[i].events = POLLIN;
            _rfds[i].revents = 0;
        }
        // 把监听fd入数组
        _rfds[0].fd = _listensock->Fd();
        _rfds[0].events = POLLIN;
        _rfds[0].revents = 0;
    }

    void Start()
    {
        _isrunning = true;
        while (true)
        {
            PrintFd();
            // 不能直接accept，等待的事情交给poll
            int timeout = -1;
            // poll，等待多个读fd
            int n = poll(_rfds, size, timeout);
            switch (n)
            {
            case 0:
                LOG(LogLevel::INFO) << "poll超时了";
                break;
            case -1:
                LOG(LogLevel::ERROR) << "poll error";
                break;
            default:
                Dispatch(); // 等待成功，将等待结果rfds处理
                break;
            }
        }
        _isrunning = false;
    }

    // 派遣任务
    void Dispatch()
    {
        for (int pos = 0; pos < size; pos++)
        {
            if (_rfds[pos].fd == defaultfd)
                continue;
            // 1.取出读就绪的fd
            if (_rfds[pos].revents & POLLIN)
            {
                // listenfd读就绪
                if (_rfds[pos].fd == _listensock->Fd())
                    Accept();
                // 普通sockfd读就绪
                else
                    Recv(pos);
            }
        }
    }

    // 获取连接
    void Accept()
    {
        InetAddr addr;
        int sockfd = _listensock->Accept(&addr); // 一定不会阻塞，因为读事件已经就绪
        if (sockfd < 0)
        {
            LOG(LogLevel::FATAL) << "accept error";
            exit(ACCEPT_ERR);
        }
        else
        {
            // 连接获取成功，找一个空位，添加
            int pos = 0;
            for (; pos < size; pos++)
            {
                if (_rfds[pos].fd == defaultfd)
                    break;
            }
            if (pos == size)
            {
                // 满了
                LOG(LogLevel::WARNING) << "_rfds is full";
                close(sockfd);
            }
            else
            {
                // 添加sockfd
                _rfds[pos].fd = sockfd;
                LOG(LogLevel::INFO) << "add sockfd to _rfds success, fd: " << sockfd;
            }
        }
    }

    void Recv(int pos)
    {
        int sockfd = _rfds[pos].fd;
        char buff[1024];
        ssize_t n = read(sockfd, buff, sizeof(buff) - 1);
        if (n < 0)
        {
            LOG(LogLevel::WARNING) << "read error";
            // 1.移除_rfds中的sockfd
            _rfds[pos].fd = defaultfd;

            // 2.关闭连接sockfd，防止文件描述符泄漏
            close(sockfd);
        }
        else if (n == 0)
        {
            LOG(LogLevel::INFO) << "client exit, remove fd from _rfds: " << sockfd;
            // 1.移除_rfds中的sockfd
            _rfds[pos].fd = defaultfd;

            // 2.关闭连接sockfd，防止文件描述符泄漏
            close(sockfd);
        }
        else
        {
            // 读到了数据
            buff[n] = 0;
            std::cout << "client says@ " << buff;
        }
    }

    void PrintFd()
    {
        std::cout << "_rfds[]: ";
        for (int i = 0; i < size; i++)
        {
            if (_rfds[i].fd == defaultfd)
                continue;
            std::cout << _rfds[i].fd << " ";
        }
        std::cout << std::endl;
    }

    void Stop()
    {
        _isrunning = false;
    }
    ~PollServer()
    {
        _listensock->Close();
    }

private:
    std::unique_ptr<Socket> _listensock;
    bool _isrunning;

    struct pollfd _rfds[size];
};