#pragma once

#include <sys/epoll.h>
#include "Log.hpp"
#include "Common.hpp"

using namespace LogModule;

class Epoller
{
public:
    Epoller() : _epfd(-1)
    {
        _epfd = epoll_create(256);
        if (_epfd < 0)
        {
            LOG(LogLevel::FATAL) << "epoll_create error";
            exit(EPOLL_CREATE_ERR);
        }
        LOG(LogLevel::INFO) << "epoll_create success, fd: " << _epfd;
    }
    
    void ADDEvent(int fd, uint32_t events)
    {
        struct epoll_event event;
        event.data.fd = fd;
        event.events = events;
        int n = epoll_ctl(_epfd, EPOLL_CTL_ADD, fd, &event);
        if (n < 0)
        {
            LOG(LogLevel::WARNING) << "epoll_ctl ADD error";
            return;
        }
        LOG(LogLevel::INFO) << "epoll_ctl ADD success, fd: " << fd;
    }

    void MODEvent(int sockfd, uint32_t events)
    {
        struct epoll_event event;
        event.data.fd = sockfd;
        event.events = events;
        int n = epoll_ctl(_epfd, EPOLL_CTL_MOD, sockfd, &event);
        if (n < 0)
        {
            LOG(LogLevel::WARNING) << "epoll_ctl MOD error";
            return;
        }
        LOG(LogLevel::INFO) << "epoll_ctl MOD success, fd: " << sockfd;
    }

    void DELEvent(int sockfd)
    {
        int n = epoll_ctl(_epfd, EPOLL_CTL_DEL, sockfd, nullptr);
        if (n < 0)
        {
            LOG(LogLevel::ERROR) << "epoll_ctl DEL error";
            return;
        }
        LOG(LogLevel::INFO) << "epoll_ctl DEL success, fd: " << sockfd;
    }
    int WaitEvent(struct epoll_event buff[], int buffsize, int timeout)
    {
        int n = epoll_wait(_epfd, buff, buffsize, timeout);
        if (n < 0)
        {
            LOG(LogLevel::ERROR) << "epoll_wait error";
        }
        return n;
    }
    ~Epoller()
    {
        if (_epfd >= 0)
            close(_epfd);
    }

private:
    int _epfd;
};