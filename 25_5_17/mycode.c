#include "mystdio.h"
#include <string.h>
#include <unistd.h>

int main()
{
    MyFile *pf = MyFopen("log.txt","a");
    //const char *msg = "MyFopen and MyFwrite\n";
    const char *msg = "MyFopen and MyFwrite";
    int cnt = 5;
    while(cnt--)
    {
        MyFwrite(msg,1,strlen(msg),pf);
        sleep(1);
    }
    MyFclose(pf);
    return 0;
}
