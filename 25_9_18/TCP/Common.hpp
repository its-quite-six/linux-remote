#pragma once
#include <iostream>
#include <string>
#include <functional>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include "Log.hpp"
#include "InetAddr.hpp"

using namespace LogModule;

enum code
{
    USAGE_ERR = 0,
    SOCKET_ERR,
    BIND_ERR,
    LISTEN_ERR,
    ACCEPT_ERR,
    CONNECT_ERR,
    FORK_ERR
};

class Nocopy
{
public:
    Nocopy()
    {
    }
    ~Nocopy()
    {
    }
    Nocopy(const Nocopy &s) = delete;
    const Nocopy &operator=(const Nocopy &s) = delete;
};

#define CONV(addr) (struct sockaddr *)addr