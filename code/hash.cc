#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <unordered_map>
#include <sw/redis++/redis.h>

#include "util.hpp"
using sw::redis::Redis;

void test1(Redis &redis)
{
    redis.flushall();
    std::cout << "hset and hget" << std::endl;
    redis.hset("key1", {std::make_pair("f1", "v1"), std::make_pair("f2", "v2")});

    auto ops = redis.hget("key1", "f2");
    if (ops)
        std::cout << "ops: " << *ops << std::endl;
}

void test2(Redis &redis)
{
    redis.flushall();
    std::cout << "hexists and hdel" << std::endl;
    redis.hset("key1", {std::make_pair("f1", "v1"), std::make_pair("f2", "v2")});
    bool exist = redis.hexists("key1", "f3");
    std::cout << exist << std::endl;

    long long del = redis.hdel("key1", "f2");
    std::cout << del << std::endl;
}

void test3(Redis &redis)
{
    redis.flushall();
    std::cout << "hkeys and hvals" << std::endl;
    redis.hset("key1", {std::make_pair("f1", "v1"), std::make_pair("f2", "v2")});

    std::vector<std::string> result;
    auto it = std::back_insert_iterator<std::vector<std::string>>(result);
    redis.hkeys("key1", it);
    Util::printContainer(result);

    result.clear();
    it = std::back_insert_iterator<std::vector<std::string>>(result);
    redis.hvals("key1", it);
    Util::printContainer(result);
}

int main()
{
    Redis redis("tcp://127.0.0.1:6379");
    // test1(redis);
    // test2(redis);
    test3(redis);
    return 0;
}