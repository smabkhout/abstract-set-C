#include "set_dynamic.h"

size_t find(void *const s[], size_t size, void *c, int (*cmp)(const void *, const void *))
{
    size_t begin = 0;
    size_t end = size;
    while (begin < end)
    {
        size_t middle = (begin + end) / 2;
        if ((cmp(s[middle], c) < 0))
        {
            begin = middle + 1;
        }
        else
        {
            end = middle;
        }
    }
    return begin;
}

void shift_right(void *s[], size_t begin, size_t end)
{
    for (size_t i = end; i > begin; --i)
    {
        s[i] = s[i - 1];
    }
}

void shift_left(void *s[], size_t begin, size_t end)
{
    for (size_t i = begin; i < end; i++)
    {
        s[i] = s[i + 1];
    }
}

struct set *set__filter(const struct set *s, int (*filter)(void *))
{
    struct set *filtered = set__empty(s->cmp, s->copy, s->del);
    for (size_t i = 0; i < s->size; ++i)
    {
        if (filter(s->s[i]))
            set__add(filtered, s->s[i]);
    }
    return filtered;
}

struct set *set__empty(int (*cmp)(const void *, const void *),
                       void *(*copy)(void const *),
                       void (*del)(void *))
{
    struct set *ensemble = malloc(sizeof(struct set));
    ensemble->capacity = 0;
    ensemble->size = 0;
    ensemble->s = NULL;
    ensemble->cmp = cmp;
    ensemble->copy = copy;
    ensemble->del = del;
    return ensemble;
}

int set__is_empty(const struct set *se)
{
    return (se->size == 0 && se->capacity == 0 && se->s == NULL);
}

int set__find(const struct set *se, void *c)
{
    if (set__is_empty(se))
        return 0;
    size_t i = find(se->s, se->size, c, se->cmp);
    return (i < se->size && se->cmp(se->s[i], c)== 0);
}

int set__add(struct set *se, void *c)
{
    if (se->size == 0)
    {
        se->s = malloc(sizeof(void *));
        se->s[0] = se->copy(c);
        se->capacity = 1;
        se->size = 1;
        return 0;
    }
    size_t indice = find(se->s, se->size, c, se->cmp);
    if (indice < se->size && se->cmp(se->s[indice], c) == 0)
        return -1;
    if (se->size >= se->capacity)
    {
        se->capacity *= 2;
        se->s = realloc(se->s, se->capacity * sizeof(void *));
    }
    shift_right(se->s, indice, se->size);
    se->s[indice] = se->copy(c);
    ++se->size;
    return 0;
}

int set__remove(struct set *se, void *c)
{
    if (se->size == 0)
        return -1;
    size_t indice = find(se->s, se->size, c, se->cmp);
    if (indice == se->size)
        return -1;
    if (se->cmp(se->s[indice], c) != 0)
        return -1;
    se->del(se->s[indice]);
    shift_left(se->s, indice, se->size-1);
    se->size -= 1;
    if (se->size == 0)
    {
        free(se->s);
        se->s = NULL;
        se->capacity = 0;
        return 0;
    }
    if (se->size <= (se->capacity / 2))
    {
        se->capacity = se->capacity / 2;
        se->s = (void **)realloc(se->s, se->capacity * sizeof(void *));
    }
    return 0;
}

size_t set__size(const struct set *se)
{
    return se->size;
}

void set__free(struct set *se)
{
    for (size_t i = 0; i < se->size; ++i)
    {
        se->del(se->s[i]);
    }
    se->size = 0;
    se->capacity = 0;
    free(se->s);
    se->s = NULL;
    free(se);
}

void set__print(const struct set *se, void (*print)(void *))
{
    for (size_t i = 0; i < se->size; ++i)
    {
        print(se->s[i]);
    }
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
    size_t diff = se->cursor - &se->s[0];
    return diff < se->size;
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