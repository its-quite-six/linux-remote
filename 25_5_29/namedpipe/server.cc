#include "namedpipe.hpp"


int main()
{
    Namedpipe p(PATH,PIPE_NAME,MODE_DEFAULT);
    FileOper f(PATH,PIPE_NAME);
    f.OpenForRead();
    f.Read();
    f.Close();

    return 0;
}