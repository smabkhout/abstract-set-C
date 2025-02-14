#include "set_sentinel.h"
#include <stdlib.h>

#define UNUSED(x) (void)(x)

void set__free(struct set* se)
{
    size_t i = 0;
    while (se->s[i] != SET__BOUND)
    {
        se->del(se->s[i++]);
    }
    free(se);
}


size_t find(void* const s[], void* c, int (*cmp)(const void*, const void*))
{
    int i = 0;
    while ((s[i] != SET__BOUND) && (cmp(s[i], c) <= 0))
    {
        if (cmp(s[i], c)>=0)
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

struct set* set__empty(int (*cmp)(const void*, const void*),
                        void * (*copy)(void const *),
                        void (*del)(void *))
{
    struct set* ensemble = malloc(sizeof(struct set));
    ensemble->s[0] = SET__BOUND;
    ensemble->s[SET__SIZE-1] = SET__CANARY;
    ensemble->cmp = cmp;
    ensemble->copy = copy;
    ensemble->del = del;
    return ensemble;
}

int set__is_empty(const struct set* se)
{
    return se->s[0] == SET__BOUND;
}

int set__find(const struct set *se, void* c)
{
    size_t i = find(se->s, c, se->cmp);
    return se->cmp(se->s[i], c) == 0;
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
    size_t indice = find(se->s, c, se->cmp);
    if (se->s[indice] == SET__BOUND)
    {
        shift_right(se->s, indice);
        se->s[indice] = se->copy(c);
        return 0;
    }
    if (se->cmp(se->s[indice], c) == 0)
        return -1;
    shift_right(se->s, indice);
    se->s[indice] = se->copy(c);
    return 0;
}

int set__remove(struct set *se, void* c)
{
    size_t indice = find(se->s, c, se->cmp);
    if (se->s[indice] == SET__BOUND)
        return -1;
    if (se->cmp(se->s[indice], c) == 0)
    {
        se->del(se->s[indice]);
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

void set__cursor_init(struct set* se)
{
    se->cursor = &se->s[0];
}

void set__cursor_next(struct set* se)
{
    ++se->cursor;
}

void* set__cursor_get(const struct set* se)
{
    return *se->cursor;
}

int set__cursor_valid(const struct set* se)
{
    return *se->cursor != SET__BOUND;
}

struct set* set__filter(struct set* s, int (*filter)(void*))
{
    struct set* filtered = set__empty(s->cmp, s->copy, s->del);
    set__cursor_init(s);
    while (set__cursor_valid(s))
    {
        void* c = set__cursor_get(s);
        if (filter(c))
            set__add(filtered, c);
        set__cursor_next(s);
    }
    return filtered;
}