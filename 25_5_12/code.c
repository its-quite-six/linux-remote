#include <stdio.h>
#include <unistd.h>


int main()
{
    execl("/usr/bin/ls","ls","-a","-l",NULL);
    return 0;
}
