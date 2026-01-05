#include <iostream>
#include <string>
#include <vector>
#include <sw/redis++/redis.h>

#include "util.hpp"
using sw::redis::Redis;

void test1(Redis &redis)
{
    redis.flushall();
    std::cout << "lpush and lrange" << std::endl;
    std::vector<std::string> vec = {"111", "222", "666"};
    redis.lpush("key1", vec.begin(), vec.end());
    // redis.lpush("key1", {"111", "222", "333"});

    std::vector<std::string> result;
    auto backit = std::back_insert_iterator<std::vector<std::string>>(result);
    redis.lrange("key1", 0, -1, backit);
    Util::printContainer(result);
}

void test2(Redis &redis)
{
    redis.flushall();
    std::cout << "rpush rpop lpop" << std::endl;
    std::vector<std::string> vec = {"111", "222", "333"};
    redis.rpush("key1", vec.begin(), vec.end());
    redis.rpop("key1");
    redis.lpop("key1");

    std::vector<std::string> result;
    auto backit = std::back_insert_iterator<std::vector<std::string>>(result);
    redis.lrange("key1", 0, -1, backit);
    Util::printContainer(result);
}

void test3(Redis &redis)
{
    redis.flushall();
    std::cout << "blpop and brpop" << std::endl;
    std::vector<std::string> vec = {"key1", "key2", "key4"};
    auto result = redis.blpop(vec.begin(), vec.end(), 5);
    if (result)
        std::cout << "result: " << result->first << ":" << result->second << std::endl;
    else
        std::cout << "timeout!" << std::endl;
}

int main()
{
    Redis redis("tcp://127.0.0.1:6379");
    // test1(redis);
    // test2(redis);
    test3(redis);
    return 0;
}