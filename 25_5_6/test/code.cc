#include <iostream>
#include <cstdio>


int main(int argc,char *argv[],char *env[])
{
    std::cout<<"after execvpe"<<std::endl;

    for(int i = 0;i<argc;i++)
    {
        printf("argv[%d]->%s\n",i,argv[i]);
    }
    printf("\n");
    for(int i = 0;env[i];i++)
    {
        printf("env[%d]->%s\n",i,env[i]);
    }
    return 0;
}
