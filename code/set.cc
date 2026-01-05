#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sw/redis++/redis.h>

#include "util.hpp"
using sw::redis::Redis;

void test1(Redis &redis)
{
    redis.flushall();
    std::cout << "sadd and smembers" << std::endl;
    std::vector<std::string> vec = {"222", "111", "333"};
    redis.sadd("key1", vec.begin(), vec.end());

    // std::vector<std::string> result;
    // auto backit = std::back_insert_iterator<std::vector<std::string>>(result);
    std::set<std::string> result;
    auto it = std::insert_iterator<std::set<std::string>>(result, result.begin());
    redis.smembers("key1", it);
    Util::printContainer(result);
}

void test2(Redis &redis)
{
    redis.flushall();
    std::cout << "simember scard spop" << std::endl;
    std::vector<std::string> vec = {"222", "111", "333"};
    redis.sadd("key1", vec.begin(), vec.end());

    bool ret = redis.sismember("key1", "444");
    std::cout << ret << std::endl;

    long long size = redis.scard("key1");
    std::cout << size << std::endl;

    auto ops = redis.spop("key1");
    if (ops)
        std::cout << "ops: " << *ops << std::endl;
}

void test3(Redis &redis)
{
    redis.flushall();
    std::cout << "sinter and sinterstore" << std::endl;
    std::vector<std::string> vec = {"1", "2", "3", "4"};
    redis.sadd("key1", vec.begin(), vec.end());
    std::vector<std::string> vec2 = {"3", "4", "5", "6"};
    redis.sadd("key2", vec2.begin(), vec2.end());

    std::vector<std::string> result;
    auto backit = std::back_insert_iterator<std::vector<std::string>>(result);
    std::vector<std::string> input = {"key1", "key2"};
    redis.sinter(input.begin(), input.end(), backit);
    Util::printContainer(result);

    long long len = redis.sinterstore("key3", input.begin(), input.end());
    std::cout << len << std::endl;
}

int main()
{
    Redis redis("tcp://127.0.0.1:6379");
    // test1(redis);
    // test2(redis);
    test3(redis);
    return 0;
}