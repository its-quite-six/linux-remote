#pragma once
#include <iostream>
#include <vector>
#include <string>

class Util
{
public:
    template <typename Container>
    static void printContainer(const Container &container)
    {
        for (const auto &e : container)
            std::cout << e << std::endl;
    }

    template <typename Container>
    static void printContainerPair(const Container &container)
    {
        for (const auto &e : container)
            std::cout << e.first << ":" << e.second << std::endl;
    }
};