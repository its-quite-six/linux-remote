#include "namedpipe.hpp"

int main()
{
    FileOper f(PATH,PIPE_NAME);
    f.OpenForWrite();
    f.Write();
    f.Close();

    return 0;
}