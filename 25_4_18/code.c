#include <stdio.h>
#define N 100
#define X 10

int main()
{
    printf("N:%d\n",N);
#ifdef X
    printf("X:%d\n",X);
#else
    printf("noX\n");
#endif
    return 0;
}
