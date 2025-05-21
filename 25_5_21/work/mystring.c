#include "mystring.h"

int mystrlen(const char *str)
{
    const char *tmp = str;
    while(*str) str++;
    return str-tmp;
}
