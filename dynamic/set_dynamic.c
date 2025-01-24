#include "set_dynamic.h"


size_t find(int const s[], size_t size, int c)
{
    size_t i = 0;
    if (c<0)
        return size;
    while ((i<size) && (s[i]<c))
    {
        ++i;
    }
    return i;
}

void shift_right(int s[], size_t begin, size_t end)
{
    for (size_t i = end; i>begin; --i)
    {
        s[i]=s[i-1];
    }
}

void shift_left(int s[], size_t begin, size_t end)
{
    for (size_t i = begin; i<end; ++i)
    {
        s[i-1]=s[i];
    }
}
