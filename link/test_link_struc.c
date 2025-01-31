#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "link.h"

void test_llm__is_end_mark()
{
    printf("%s...", __func__);
    const struct lelement element = {.data=10, .next=LLM_SENTINEL_PTR};
    assert(llm__is_end_mark(LLM_SENTINEL_PTR)==1);
    assert(llm__is_end_mark(&element)==0);
    puts("PASSED");
}

void test_llm__next()
{
    printf("%s...", __func__);
    const struct lelement element1 = {.data=10, .next=LLM_SENTINEL_PTR};
    const struct lelement element2 = {.data=5, .next=(struct lelement*) &element1};
    assert(llm__next(&element1)==LLM_SENTINEL_PTR);
    assert(llm__next(&element2)==&element1);
    puts("PASSED");
}

void test_lnk__empty()
{
    printf("%s...", __func__);
    struct link link = lnk__empty();
    assert(link.head==LLM_SENTINEL_PTR);
    puts("PASSED");
}

void test_lnk__first()
{
    printf("%s...", __func__);
    const struct link link = {.head = LLM_SENTINEL_PTR};
    assert(lnk__first(&link)==LLM_SENTINEL_PTR);
    puts("PASSED");
}

void test_lnk__add_after()
{
    printf("%s...", __func__);
    struct lelement element2 = {.data=10, .next=LLM_SENTINEL_PTR};
    struct lelement element1 = {.data=5, .next=&element2};
    struct lelement add = {.data=7, .next=NULL};
    struct link link = {.head = &element1};
    int i = lnk__add_after(&link, &element1, &add);
    assert(i==0);
    assert(add.next == &element2);
    assert(element1.next == &add);
    assert(element2.next == LLM_SENTINEL_PTR);
    puts("PASSED");
}

void test_lnk__remove_after()
{
    printf("%s...", __func__);
    struct lelement element2 = {.data=10, .next=LLM_SENTINEL_PTR};
    struct lelement element1 = {.data=5, .next=&element2};
    struct lelement element0 = {.data=7, .next=&element1};
    struct link link = {.head = &element0};
    struct lelement* remove = lnk__remove_after(&link, &element0);
    assert(&element1 == remove);
    assert(remove->next == NULL);
    assert(element1.next == NULL);
    assert(element0.next == &element2);
    assert(element2.next == LLM_SENTINEL_PTR);
    puts("PASSED");
}

void test_find()
{
    printf("%s...", __func__);/*
    struct lelement element2 = {.data=10, .next=LLM_SENTINEL_PTR};
    struct lelement element1 = {.data=5, .next=&element2};
    struct lelement element0 = {.data=7, .next=&element1};
    struct link link = {.head = &element0};*/

    puts("PASSED");
}





int main () {
    printf("%s\n", __FILE__);
    puts("LINK :");
    test_llm__is_end_mark();
    test_llm__next();
    test_lnk__empty();
    test_lnk__first();
    test_lnk__add_after();
    test_lnk__remove_after();
    test_find();
    
    return EXIT_SUCCESS;
}