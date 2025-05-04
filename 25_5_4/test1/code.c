#include <stdio.h>
#include <string.h>
#include <errno.h>

int main()
{
    FILE* pf = fopen("test.txt","r");
    if(pf==NULL)
    {
        printf("strerror:%s\n",strerror(errno));
        return errno;
    }
    fclose(pf);
    return 0;
}




//int main()
//{
//    printf("process\n");
//   // return 10;
//    return 0;
//}
