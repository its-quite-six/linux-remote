#include <stdio.h>

extern char **environ;

int main(int agrc,char *argv[])
{
    for(int i = 0;i<agrc;i++)
    {
        printf("argv[%d]->%s\n",i,argv[i]);
    }
    for(int i = 0;environ[i];i++)
    {
        printf("environ[%d]->%s\n",i,environ[i]);
    }
    return 0;
}
