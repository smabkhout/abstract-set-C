#include <stdlib.h>
#include <limits.h>

#include "link.h"
#include "set_link.h"

struct lelement * find(struct link *l, int f)
{
    struct lelement* e = lnk__first(l);
    if (e == LLM_SENTINEL_PTR)
        return NULL;
    if (e->data >= f)
        return NULL;
    struct lelement* maillon = NULL;
    while (!llm__is_end_mark(e) && e->data < f)
    {
        maillon = e;
        e = llm__next(e);
    }
    return maillon;
}

struct set* set__filter(const struct set* s, int (*filter)(int))
{
    struct set* filtered = set__empty();
    struct lelement* e = lnk__first(s->l);
    struct lelement* maillon = NULL;
    while (!llm__is_end_mark(e))
    {
        maillon = llm__next(e);
        if (filter(e->data))
            set__add(filtered, e->data);
        e = maillon;
    }
    return filtered;
}

struct set* set__empty(void)
{
    struct set* ensemble = malloc(sizeof(struct set));
    struct link* l = malloc(sizeof(struct link));
    l->head = LLM_SENTINEL_PTR;
    ensemble->l = l;
    return ensemble;
}

int set__is_empty(const struct set* se)
{
    return se->l->head == LLM_SENTINEL_PTR;
}

int set__find(const struct set *se, int c)
{
    struct lelement* maillon = find(se->l, c);
    if (maillon)
        return maillon->next->data == c;
    return se->l->head->data == c;
}

size_t set__size(const struct set *se)
{
    size_t count = 0;
    struct lelement* e = se->l->head;
    while (!llm__is_end_mark(e))
    {
        e = llm__next(e);
        ++count;
    }
    return count;
}

int set__add(struct set *se, int c)
{
    if (c<0)
        return -1;
    if (se->l->head->data == c)
        return -1;
    struct lelement* maillon = find(se->l, c);
    if (maillon == NULL)
    {
        struct lelement* add = malloc(sizeof(struct lelement));
        add->data = c;
        add->next = se->l->head;
        se->l->head = add;
        return 0;
    }
    if (maillon->next->data == c)
        return -1;
    struct lelement* add = malloc(sizeof(struct lelement));
    add->data = c;
    return lnk__add_after(se->l, maillon, add);
}

int set__remove(struct set *se, int c)
{
    if (c<0)
        return -1;
    if (se->l->head->data == c)
    {
        struct lelement* removed = se->l->head;
        se->l->head = se->l->head->next;
        free(removed);
        return 0;
    }
    struct lelement* maillon = find(se->l, c);
    if (maillon == NULL)
        return -1;
    if (maillon->next->data != c)
        return -1;
    struct lelement* removed = lnk__remove_after(se->l, maillon);
    free(removed);
    return 0;
}

void set__free(struct set* se)
{
    struct lelement* e = lnk__first(se->l);
    struct lelement* maillon = NULL;
    while (!llm__is_end_mark(e))
    {
        maillon = llm__next(e);
        free(e);
        e = maillon;
    }
    free(se->l);
    free(se);
}

void set__print(const struct set* se)
{
    struct lelement* maillon = NULL;
    int stop = 0;
    if (llm__is_end_mark(se->l->head))
    {
        stop = 1;
        puts("{}");
    }
    else
        printf("{%d", se->l->head->data);
    maillon = se->l->head->next;
    while (!llm__is_end_mark(maillon))
    {
        printf(", %d", maillon->data);
        maillon = llm__next(maillon);
    }
    if (!stop)
        printf("}\n");
}