#include "msgqueue.hpp"

int main()
{
    Client c;
    while (true)
    {
        std::string msg;
        std::cout << "Please Enter# ";
        std::getline(std::cin, msg);
        c.Send(msg);
        if (msg == "exit")
            break;
    }

    return 0;
}