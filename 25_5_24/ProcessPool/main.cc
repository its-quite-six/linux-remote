#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include "ProcessPool.hpp"

int main()
{
    pid_t pid = fork();
    if (pid == 0)
    {
        ProcessPool pool(5);
        int cnt = 5;
        while (cnt--)
        {
            sleep(1);
            pool.Run();
        }
        sleep(10);
        pool.Close();
        exit(0);
    }
    int status;
    waitpid(pid, &status, 0);
    std::cout << "main exit code:" << ((status >> 8) & 0xFF) << " signal code:" << (status & 0x7F) << std::endl;

    /*ProcessPool pool(5);
    while (true)
    {
        sleep(1);
        pool.Run();
    }
    sleep(10000);*/
    return 0;
}