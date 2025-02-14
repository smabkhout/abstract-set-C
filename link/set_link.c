#include <stdlib.h>
#include <limits.h>

#include "link.h"
#include "set_link.h"

struct lelement *find(struct link *l, void *f, int (*cmp)(const void *, const void *))
{
    struct lelement *e = lnk__first(l);
    if (e == LLM_SENTINEL_PTR)
        return NULL;
    if (cmp(e->data, f) >= 0)
        return NULL;
    struct lelement *maillon = NULL;
    while (!llm__is_end_mark(e) && cmp(e->data, f) < 0)
    {
        maillon = e;
        e = llm__next(e);
    }
    return maillon;
}

struct set *set__empty(int (*cmp)(const void *, const void *),
                       void *(*dcopy)(void const *),
                       void (*dfree)(void *))
{
    struct set *ensemble = malloc(sizeof(struct set));
    struct link *l = malloc(sizeof(struct link));
    l->head = LLM_SENTINEL_PTR;
    ensemble->l = l;
    ensemble->cmp = cmp;
    ensemble->dcopy = dcopy;
    ensemble->dfree = dfree;
    return ensemble;
}

int set__is_empty(const struct set *se)
{
    return se->l->head == LLM_SENTINEL_PTR;
}

int set__find(const struct set *se, void *c)
{
    if (set__is_empty(se))
        return 0;
    struct lelement *maillon = find(se->l, c, se->cmp);
    if (maillon)
        return se->cmp(maillon->next->data, c) == 0;
    return se->cmp(se->l->head->data, c) == 0;
}

size_t set__size(const struct set *se)
{
    size_t count = 0;
    struct lelement *e = se->l->head;
    while (!llm__is_end_mark(e))
    {
        e = llm__next(e);
        ++count;
    }
    return count;
}

int set__add(struct set *se, void *c)
{
    struct lelement *maillon = find(se->l, c, se->cmp);
    if (maillon == NULL)
    {
        if (!set__is_empty(se) && se->cmp(se->l->head->data, c) == 0)
            return -1;
        struct lelement *add = malloc(sizeof(struct lelement));
        add->data = se->dcopy(c);
        return lnk__add_head(se->l, add);
    }

    if (maillon->next != &sentinel && se->cmp(maillon->next->data, c) == 0)
        return -1;
    struct lelement *add = malloc(sizeof(struct lelement));
    add->data = se->dcopy(c);
    return lnk__add_after(se->l, maillon, add);
}

int set__remove(struct set *se, void *c)
{
    if (set__is_empty(se))
        return -1;
    if (se->cmp(se->l->head->data, c) == 0)
    {
        struct lelement *removed = lnk__remove_head(se->l);
        se->dfree(removed->data);
        free(removed);
        return 0;
    }
    struct lelement *maillon = find(se->l, c, se->cmp);
    if (maillon == NULL)
        return -1;
    if (llm__is_end_mark(maillon->next))
        return -1;
    if (se->cmp(maillon->next->data, c) != 0)
        return -1;
    struct lelement *removed = lnk__remove_after(se->l, maillon);
    se->dfree(removed->data);
    free(removed);
    return 0;
}

void set__free(struct set *se)
{
    struct lelement *e = lnk__first(se->l);
    struct lelement *maillon = NULL;
    while (!llm__is_end_mark(e))
    {
        maillon = llm__next(e);
        se->dfree(e->data);
        free(e);
        e = maillon;
    }
    free(se->l);
    free(se);
}

void set__print(const struct set *se, void (*print)(void *))
{
    struct lelement *maillon = NULL;
    int stop = 0;
    if (llm__is_end_mark(se->l->head))
    {
        stop = 1;
        puts("{}");
    }
    else
        print(se->l->head->data);
    maillon = se->l->head->next;
    while (!llm__is_end_mark(maillon))
    {
        print(maillon->data);
        maillon = llm__next(maillon);
    }
    if (!stop)
        printf("}\n");
}

void set__cursor_init(struct set* se)
{
    se->cursor = lnk__first(se->l);
}

void set__cursor_next(struct set* se)
{
    se->cursor = llm__next(se->cursor);
}

void* set__cursor_get(const struct set* se)
{
    return se->cursor->data;
}

int set__cursor_valid(const struct set* se)
{
    return !llm__is_end_mark(se->cursor);
}

struct set* set__filter(struct set* s, int (*filter)(void*))
{
    struct set* filtered = set__empty(s->cmp, s->dcopy, s->dfree);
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