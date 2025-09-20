#pragma once
#include <string>
#include <cstdlib>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include "Common.hpp"
#include "Log.hpp"

using namespace LogModule;
const std::string filename = "/dev/null";

void Daemon(int nochdir, int noclose)
{
    // 不受信号影响
    signal(SIGPIPE, SIG_IGN);
    signal(SIGCHLD, SIG_IGN);

    // 创建新会话
    if (fork() > 0)
        exit(0);
    setsid();

    if (nochdir == 0)
        chdir("/");

    if (noclose == 0)
    {
        int fd = open(filename.c_str(), O_RDWR);
        if (fd < 0)
        {
            LOG(LogLevel::FATAL) << "open error";
            exit(OPEN_ERR);
        }
        // 重定向文件描述符
        dup2(fd, 0);
        dup2(fd, 1);
        dup2(fd, 2);
        close(fd);   //注意最后要将不需要的fd关闭，0,1,2才有用
    }
}