#include "set_sentinel.h"
#include <stdlib.h>

#define UNUSED(x) (void)(x)

void set__free(struct set* se)
{
    free(se);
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
    size_t i = begin;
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

struct set* set__filter(const struct set* s, int (*filter)(int))
{
    struct set* filtered = set__empty();
    size_t i = 0;
    while (s->s[i] != SET__BOUND)
    {
        if (filter(s->s[i]))
            set__add(filtered, s->s[i]);
        ++i;
    }
    return filtered;
}

struct set* set__empty()
{
    struct set* ensemble = malloc(sizeof(struct set));
    ensemble->s[0] = SET__BOUND;
    ensemble->s[SET__SIZE-1] = SET__CANARY;
    return ensemble;
}

int set__is_empty(const struct set* se)
{
    return se->s[0] == SET__BOUND;
}

int set__find(const struct set *se, int c)
{
    size_t i = find(se->s, c);
    return se->s[i] == c;
}

size_t set__size(const struct set *se)
{
    size_t i = 0;
    while(se->s[i] != SET__BOUND)
    {
        ++i;
    }
    return i;
}

int set__add(struct set *se, int c)
{
    if (c<0)
        return -1;
    if (se->s[SET__SIZE-1]!=SET__CANARY)
        return -1;
    size_t indice = find(se->s, c);
    if (se->s[indice] == c)
        return -1;
    shift_right(se->s, indice);
    se->s[indice] = c;
    return 0;
}

int set__remove(struct set *se, int c)
{
    if (c<0)
        return -1;
    size_t indice = find(se->s, c);
    if (se->s[indice] == c)
    {
        shift_left(se->s, indice+1);
        se->s[SET__SIZE-1] = SET__CANARY;
        return 0;
    }
    else
        return -1;
}

void set__print(const struct set* se)
{
    int i = 0;
    printf("{%d", se->s[i++]);
    while(se->s[i] != SET__BOUND)
    {
        printf(", %d", se->s[i++]);
    }
    printf("}\n");
}