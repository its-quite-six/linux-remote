#include "Thread.hpp"
#include <unistd.h>

using namespace quitesix;

void func(int x)
{
    int cnt = 10;
    while (true)
    {
        sleep(1);
        std::cout << "我是一个线程，我当前正在运行" << std::endl;
    }
}

int main()
{
    Thread<int> t(func);
    t.Start();
    // sleep(5);
    // t.Detach();
    // sleep(20);
    // sleep(5);
    // t.Stop();
    // sleep(100);
    t.Join();
    sleep(100);
    return 0;
}