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

struct set set__empty()
{
    struct set s = {NULL, 0, 0};
    return s;
}

int set__is_empty(const struct set* se)
{
    return se->size == 0;
}

int set__find(const struct set *se, int c)
{
    size_t i = find(se->s, se->size, c);
    return se->s[i] == c;
}