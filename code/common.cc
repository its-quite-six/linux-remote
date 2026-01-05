#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <sw/redis++/redis.h>

#include "util.hpp"
using sw::redis::Redis;

void test1(Redis &redis)
{
    std::cout << "测试连通性：ping" << std::endl;
    std::string str = redis.ping();
    std::cout << "str: " << str << std::endl;
}

void test2(Redis &redis)
{
    redis.flushall();
    std::cout << "set and get" << std::endl;
    redis.set("key1", "666");
    auto result = redis.get("key2");
    if (result)
        std::cout << "result: " << *result << std::endl;
    else
        std::cout << "key not exists" << std::endl;
}

void test3(Redis &redis)
{
    redis.flushall();
    std::cout << "mset and mget" << std::endl;
    redis.mset({std::make_pair("key1", "111"),
                std::make_pair("key2", "222"),
                std::make_pair("key3", "333")});
    std::vector<std::pair<std::string, std::string>>
        vec({{"key3", "333"}, {"key4", "444"}});
    redis.mset(vec.begin(), vec.end());

    std::vector<std::string> result;
    auto backit = std::back_insert_iterator<std::vector<std::string>>(result);
    redis.mget({"key1", "key3", "key4"}, backit);
    Util::printContainer(result);
}

void test4(Redis &redis)
{
    redis.flushall();
    std::cout << "getrange and setrange" << std::endl;
    redis.set("key1", "123456");
    auto ret = redis.getrange("key1", 1, -2);
    std::cout << "ret: " << ret << std::endl;

    redis.setrange("key1", 1, "666");
    auto ops = redis.get("key1");
    if (ops)
        std::cout << "ops: " << *ops << std::endl;
}

void test5(Redis &redis)
{
    redis.flushall();
    std::cout << "incr and decr" << std::endl;
    redis.set("key1", "666");
    redis.incr("key1");
    auto ops = redis.get("key1");
    if (ops)
        std::cout << "ops: " << *ops << std::endl;

    redis.decr("key1");
    ops = redis.get("key1");
    if (ops)
        std::cout << "ops: " << *ops << std::endl;
}

void test6(Redis &redis)
{
    redis.flushall();
    std::cout << "expire and ttl" << std::endl;
    redis.set("key1","666");
    redis.expire("key1", 10);

    std::this_thread::sleep_for(std::chrono::seconds(3));
    long long ret = redis.ttl("key1");
    std::cout << "ret: " << ret << std::endl;
}

int main()
{
    Redis redis("tcp://127.0.0.1:6379");
    // test1(redis);
    // test2(redis);
    // test3(redis);
    // test4(redis);
    // test5(redis);
    test6(redis);
    return 0;
}