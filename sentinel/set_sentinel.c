#include "set_sentinel.h"

#define UNUSED(x) (void)(x)

void set__free(struct set* se)
{
    UNUSED(se);
}


size_t find(int const s[], int c)
{
    int i = 0;
    while ((s[i] != SET__BOUND) && (s[i]<=c))
    {
        if (s[i] == c)
            return i;
        ++i;
    }
    return i;
}

void shift_right(int s[], size_t begin)
{
    size_t i = 0;
    while (s[i] != SET__BOUND)
    {
        ++i;
    }
    while (i != begin-1)
    {
        s[i+1] = s[i];
        --i;
    }
}

void shift_left(int s[], size_t begin)
{
    while (s[begin-1] != SET__BOUND)
    {
        s[begin-1] = s[begin];
        ++begin;
    }
}