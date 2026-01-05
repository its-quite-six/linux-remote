#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <sw/redis++/redis.h>

#include "util.hpp"
using sw::redis::Redis;

void test1(Redis &redis)
{
    redis.flushall();
    std::cout << "zadd and zrange" << std::endl;

    redis.zadd("key1", {std::make_pair("zhangsan", 178.5),
                        std::make_pair("lisi", 172.1),
                        std::make_pair("wangwu", 180.6)});

    // std::map<std::string, double> result;
    // auto it = std::insert_iterator<std::map<std::string, double>>(result, result.begin());
    std::vector<std::pair<std::string, double>> result;
    auto backit = std::back_insert_iterator<std::vector<std::pair<std::string, double>>>(result);
    redis.zrange("key1", 0, -1, backit);
    Util::printContainerPair(result);
}

void test2(Redis &redis)
{
    redis.flushall();
    std::cout << "zcard and zrem" << std::endl;
    redis.zadd("key1", {std::make_pair("zhangsan", 178.5),
                        std::make_pair("lisi", 172.1),
                        std::make_pair("wangwu", 180.6)});

    long long len = redis.zcard("key1");
    std::cout << len << std::endl;

    long long rem = redis.zrem("key1", "lisi");
    std::cout << rem << std::endl;
}

void test3(Redis &redis)
{
    redis.flushall();
    std::cout << "zscore and zrank" << std::endl;
    redis.zadd("key1", {std::make_pair("zhangsan", 178.5),
                        std::make_pair("lisi", 172.1),
                        std::make_pair("wangwu", 180.6)});

    auto score = redis.zscore("key1", "wangwu");
    if(score)
        std::cout << *score << std::endl;

    auto rank = redis.zrank("key1", "lisi");
    if (rank)
        std::cout << "rank: " << *rank << std::endl;
}

int main()
{
    Redis redis("tcp://127.0.0.1:6379");
    // test1(redis);
    // test2(redis);
    test3(redis);
    return 0;
}