#include <iostream>
#include <stdio.h>

int main()
{
    std::cout<<"cout\n";
    fprintf(stdout,"stdout\n");

    std::cerr<<"cerr\n";
    fprintf(stderr,"stderr\n");

    return 0;
}
