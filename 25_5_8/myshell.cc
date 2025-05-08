#include <string>
#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGC 128

//命令行参数表
char *g_argv[MAX_ARGC];
int g_argc = 0;


#define MAX_ENVS 200
//环境变量表，键值对
char *g_env[MAX_ENVS];
int g_envs = 0;

//上一次程序的退出码
int lastexit = 0;

const char* get_username()
{
    const char* username = getenv((const char*)"USER");
    return username == NULL ? "None" : username;
}

const char* get_hostname()
{
    const char* hostname = getenv((const char*)"HOSTNAME");
    return hostname == NULL ? "None" : hostname;
}

const char* get_pwd()
{
    char pwd[MAX_LINE];
    //const char* pwd = getenv((const char*)"PWD");
    std::string PWD = getcwd(pwd,MAX_LINE);
    if(PWD.empty())
    {
        return "None";
    }
    return PWD.c_str();
}

//获取家目录
const char* get_home()
{
    const char* home = getenv((const char*)"HOME");
    return home == NULL ? "None" : home;
}

//获取最后一个路径的名称
const char* GetLastPWD()
{
    std::string pwd = get_pwd();
    //根目录
    if(pwd.size()==1)
        return "/";
    std::string::reverse_iterator rit = pwd.rbegin();
    std::string ret;
    while(rit!=pwd.rend() && *rit!='/')
    {
        ret.push_back(*rit);
        ++rit;
    }
    reverse(ret.begin(),ret.end());
    return ret.c_str();
}

#define MAX_PROMPT 1024
void MakePrompt(char* prompt)
{
#define STYLE "[%s@%s %s]# "
    snprintf(prompt,MAX_PROMPT,STYLE,get_username(),get_hostname(),GetLastPWD());
}

void PrintPrompt()
{
    //1.打印提示符
    char prompt[MAX_PROMPT];
    MakePrompt(prompt);
    printf("%s",prompt);
    fflush(stdout);
}

bool GetInput(char commandline[])
{
    char* ret = fgets(commandline,MAX_LINE,stdin);
    if(ret==NULL)
        return false;
    commandline[strlen(commandline)-1]='\0';
    return true;
}

bool SpliceString(char commandline[])
{ 
#define space " "
    g_argc = 0;
    g_argv[g_argc++] = strtok(commandline,space);
    while((bool)(g_argv[g_argc++]=strtok(NULL,space)));
    g_argv[g_argc] = NULL;
    --g_argc;
    return true;
}

void CD()
{
    std::string env = "PWD";
    //修改当前路径为家目录，修改环境变量
    if(strcmp(g_argv[1],"~")==0)
    {
        const char* home = get_home();
        chdir(home);
        setenv(env.c_str(),home,1);
        return;
    }
    //修改当前工作路径，修改成功，修改环境变量PWD
    else if(chdir(g_argv[1])==0)
    {
        setenv(env.c_str(),g_argv[1],1);
    }
}

void ECHO()
{
    std::string content = g_argv[1];
    if(content[0]=='$')
    {
        //上一次程序退出码
        if(content=="$?")
        {
            std::cout << lastexit << std::endl;
        }
        //打印环境变量的值
        else
        {
            //获得环境变量的键值
            std::string env_key(content.begin()+1,content.end());
            const char* env_value = getenv(env_key.c_str());
            std::cout << env_value << std::endl;
        }
    }
    else
    {
        std::cout << g_argv[1] << std::endl;
    }
}

bool CheckBuiltIncommand()
{
    if(strcmp(g_argv[0],"cd")==0)
    {
        CD();
        lastexit = 0;
        return true;
    }
    else if (strcmp(g_argv[0],"echo")==0)
    {
        ECHO();
        lastexit = 0;
        return true;
    }
    return false;
}


void Excute()
{
    pid_t pid = fork();
    if(pid==0)
    {
        execvp(g_argv[0],g_argv);
    }
    int status;
    waitpid(pid,&status,0);
    lastexit = WEXITSTATUS(status);
}

void InitEnv()
{
    //从全局的environ读取环境变量，即从父进程bash读取
    extern char **environ;
    g_envs=0;
    //遍历环境变量，添加到自身环境变量表中
    for(int i = 0;environ[i];i++)
    {
        g_env[i] = (char*)malloc(strlen(environ[i])+1);
        memcpy(g_env[i],environ[i],strlen(environ[i])+1);
        ++g_envs;
    }
    //添加
    const char *myenv = "MYVAL=12345678";
    g_env[g_envs] = (char*)malloc(strlen(myenv)+1);
    memcpy(g_env[g_envs],myenv,strlen(myenv)+1);
    ++g_envs;
    g_env[g_envs] = NULL;
    for(int i = 0;g_env[i];i++)
    {
        putenv(g_env[i]);
    }
}

int main()
{
    InitEnv();
    char commandline[MAX_LINE];
    memset(commandline,0,MAX_LINE);
    while(true)
    {
        //1.打印提示符
        PrintPrompt();
        //2.获取输入的字符串
        if(!GetInput(commandline) || strlen(commandline)==0)
            continue;
        //3.以空格为分割，分割字符串,存到命令行参数表中
        if(!SpliceString(commandline))
            continue;
        //4.检查是否是内建命令，若是由父进程执行
        if(CheckBuiltIncommand())
            continue;
        //5.创建子进程，子进程程序替换执行命令
        Excute();
    }
    return 0;
}
