#include <iostream>
#include <string>
#include <vector>
#include <cstdio>
#include <pthread.h>
#include <unistd.h>

// 等待是需要等，什么条件才会等呢？票数为0，等待之前，就要对资源的数量进行判定。
// 判定本身就是访问临界资源！，判断一定是在临界区内部的.
// 判定结果，也一定在临界资源内部。所以，条件不满足要休眠，一定是在临界区内休眠的!
// 证明一件事情：条件变量，可以允许线程等待
//                       可以允许一个线程唤醒在cond等待的其他线程， 实现同步过程

#define THREAD_NUM 5
int cnt = 1000;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *threadrun(void *arg)
{
    std::string name = static_cast<char *>(arg);
    delete[] (char *)arg;

    while (true)
    {
        // 申请锁
        pthread_mutex_lock(&mutex);
        // 直接等待，要唤醒才能访问
        pthread_cond_wait(&cond, &mutex);
        std::cout << name << " 当前cnt的值为: " << cnt << std::endl;
        cnt++;
        // 释放锁
        pthread_mutex_unlock(&mutex);
    }
}

int main()
{
    std::vector<pthread_t> tids;
    for (int i = 0; i < THREAD_NUM; i++)
    {
        pthread_t tid;
        char *name = new char[64];
        snprintf(name, 64, "thread-%d", i);
        pthread_create(&tid, nullptr, threadrun, (void *)name);
    }

    while (true)
    {
        // 每隔1秒唤醒一个线程
        sleep(1);
        pthread_cond_signal(&cond);
    }

    for (int i = 0; i < THREAD_NUM; i++)
    {
        pthread_join(tids[i], nullptr);
    }

    return 0;
}