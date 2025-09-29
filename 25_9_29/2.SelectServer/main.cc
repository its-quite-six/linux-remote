#include <iostream>
#include <memory>
#include "SelectServer.hpp"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " port" << std::endl;
        exit(USAGE_ERR);
    }
    uint16_t port = std::stoi(argv[1]);
    InetAddr addr(port);

    std::unique_ptr<SelectServer> selectserver = std::make_unique<SelectServer>(addr);
    selectserver->Start();



    return 0;
}