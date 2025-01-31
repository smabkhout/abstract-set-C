#include <assert.h>
#include <limits.h>
#include <stdlib.h>

#include "link.h"

const struct lelement sentinel = {INT_MAX, 
					 (struct lelement *) &sentinel}; 

int llm__is_end_mark(const struct lelement *e)
{
    return (e == LLM_SENTINEL_PTR);
}

struct lelement *llm__next(const struct lelement *e)
{
    return e->next;
}

struct link lnk__empty(void)
{
    struct link h = {.head = LLM_SENTINEL_PTR};
    return h;
}

struct lelement *lnk__first(const struct link *l)
{
    return l->head;
}

int lnk__add_head(struct link *l, struct lelement *add)
{
    add->next = l->head;
    l->head = add;
    return 0;
}

struct lelement *lnk__remove_head(struct link *l)
{
    if (l->head == LLM_SENTINEL_PTR)
        return NULL;
    struct lelement* removed = l->head;
    l->head = l->head->next;
    removed->next = NULL;
    return removed;
}

int lnk__add_after(struct link *l, struct lelement *after, struct lelement * add)
{
    (void) l;
    add->next = after->next;
    after->next = add;
    return 0;
}

struct lelement *lnk__remove_after(struct link *l, struct lelement *after)
{
    (void) l;
    if (llm__is_end_mark(after->next))
        return NULL;
    struct lelement* removed = after->next;
    after->next = removed->next;
    removed->next = NULL;
    return removed;
}