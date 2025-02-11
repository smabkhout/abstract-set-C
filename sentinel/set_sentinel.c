#include "set_sentinel.h"
#include <stdlib.h>

#define UNUSED(x) (void)(x)

void set__free(struct set* se)
{
    free(se);
}


size_t find(void* const s[], void* c, int (*dcmp)(const void*, const void*))
{
    int i = 0;
    while ((s[i] != SET__BOUND) && (dcmp(s[i], c) <= 0))
    {
        if (dcmp(s[i], c))
            return i;
        ++i;
    }
    return i;
}

void shift_right(void* s[], size_t begin)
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

void shift_left(void* s[], size_t begin)
{
    while (s[begin-1] != SET__BOUND)
    {
        s[begin-1] = s[begin];
        ++begin;
    }
}

struct set* set__filter(const struct set* s, int (*filter)(void*))
{
    struct set* filtered = set__empty(s->dcmp, s->dcopy, s->dfree);
    size_t i = 0;
    while (i<set__size(s))
    {
        if (filter(s->s[i]))
            set__add(filtered, s->s[i]);
        ++i;
    }
    return filtered;
}

struct set* set__empty(int (*dcmp)(const void*, const void*),
                        void * (*dcopy)(void const *),
                        void (*dfree)(void *))
{
    struct set* ensemble = malloc(sizeof(struct set));
    ensemble->s[0] = SET__BOUND;
    ensemble->s[SET__SIZE-1] = SET__CANARY;
    ensemble->dcmp = dcmp;
    ensemble->dcopy = dcopy;
    ensemble->dfree = dfree;
    return ensemble;
}

int set__is_empty(const struct set* se)
{
    return se->s[0] == SET__BOUND;
}

int set__find(const struct set *se, void* c)
{
    size_t i = find(se->s, c, se->dcmp);
    return se->dcmp(se->s[i], c) == 0;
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

int set__add(struct set *se, void* c)
{
    if (se->s[SET__SIZE-1]!=SET__CANARY)
        return -1;
    size_t indice = find(se->s, c, se->dcmp);
    if (se->dcmp(se->s[indice], c) == 0)
        return -1;
    shift_right(se->s, indice);
    se->s[indice] = se->dcopy(c);
    return 0;
}

int set__remove(struct set *se, void* c)
{
    size_t indice = find(se->s, c, se->dcmp);
    if (se->dcmp(se->s[indice], c) == 0)
    {
        se->dfree(se->s[indice]);
        shift_left(se->s, indice+1);
        se->s[SET__SIZE-1] = SET__CANARY;
        return 0;
    }
    else
        return -1;
}

void set__print(const struct set * se, void (*print)(void *))
{
    int i = 0;
    while(se->s[i] != SET__BOUND)
    {
        print(se->s[i++]);
    }
    printf("}\n");
}