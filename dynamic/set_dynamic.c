#include "set_dynamic.h"


size_t find(int const s[], size_t size, int c)
{
    size_t i = 0;
    while ((i<size) && (s[i]<c))
    {
        ++i;
    }
    return i;
}