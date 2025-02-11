#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "link.h"
#include "set_link.h"
/*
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
    printf("%s...", __func__);
    struct lelement* element0 = malloc(sizeof(struct lelement));
    struct lelement* element1 = malloc(sizeof(struct lelement));
    struct lelement* element2 = malloc(sizeof(struct lelement));
    struct lelement* element3 = malloc(sizeof(struct lelement));
    struct link* link = malloc(sizeof(struct link));
    link->head = element0;
    element0->data = 0;
    element0->next = element1;
    element1->data = 5;
    element1->next = element2;
    element2->data = 7;
    element2->next = element3;
    element3->data = 12;
    element3->next = LLM_SENTINEL_PTR;
    assert(find(link, 7)==element1);
    assert(find(link, 0)==NULL);
    assert(find(link, 5)==element0);
    assert(find(link, 12)==element2);
    assert(find(link, 4)==element0);
    assert(find(link, 9)==element2);
    link->head = LLM_SENTINEL_PTR;
    assert(find(link, 0)==NULL);
    assert(find(link, 5)==NULL);
    assert(find(link, 9)==NULL);
    free(element0);
    free(element1);
    free(element2);
    free(element3);
    free(link);
    puts("PASSED");
}

void test_set__empty()
{
    printf("%s...", __func__);
    struct set* ensemble = set__empty();
    assert(ensemble->l->head == LLM_SENTINEL_PTR);
    free(ensemble->l);
    struct lelement* element0 = malloc(sizeof(struct lelement));
    struct lelement* element1 = malloc(sizeof(struct lelement));
    struct lelement* element2 = malloc(sizeof(struct lelement));
    struct lelement* element3 = malloc(sizeof(struct lelement));
    struct link* link = malloc(sizeof(struct link));
    link->head = element0;
    element0->data = 0;
    element0->next = element1;
    element1->data = 5;
    element1->next = element2;
    element2->data = 7;
    element2->next = element3;
    element3->data = 12;
    element3->next = LLM_SENTINEL_PTR;
    ensemble->l = link;
    assert(ensemble->l->head != LLM_SENTINEL_PTR);
    free(element0);
    free(element1);
    free(element2);
    free(element3);
    free(link);
    free(ensemble);
    puts("PASSED");
}

void test_set__is_empty()
{
    printf("%s...", __func__);
    struct set* ensemble = set__empty();
    assert(set__is_empty(ensemble));
    free(ensemble->l);
    struct lelement* element0 = malloc(sizeof(struct lelement));
    struct lelement* element1 = malloc(sizeof(struct lelement));
    struct lelement* element2 = malloc(sizeof(struct lelement));
    struct lelement* element3 = malloc(sizeof(struct lelement));
    struct link* link = malloc(sizeof(struct link));
    link->head = element0;
    element0->data = 0;
    element0->next = element1;
    element1->data = 5;
    element1->next = element2;
    element2->data = 7;
    element2->next = element3;
    element3->data = 12;
    element3->next = LLM_SENTINEL_PTR;
    ensemble->l = link;
    assert(!set__is_empty(ensemble));
    free(element0);
    free(element1);
    free(element2);
    free(element3);
    free(link);
    free(ensemble);
    puts("PASSED");
}

void test_set__find()
{
    printf("%s...", __func__);
    struct set* ensemble = set__empty();
    struct lelement* element0 = malloc(sizeof(struct lelement));
    struct lelement* element1 = malloc(sizeof(struct lelement));
    struct lelement* element2 = malloc(sizeof(struct lelement));
    struct lelement* element3 = malloc(sizeof(struct lelement));
    struct link* link = malloc(sizeof(struct link));
    link->head = element0;
    element0->data = 0;
    element0->next = element1;
    element1->data = 5;
    element1->next = element2;
    element2->data = 7;
    element2->next = element3;
    element3->data = 12;
    element3->next = LLM_SENTINEL_PTR;
    free(ensemble->l);
    ensemble->l = link;
    assert(set__find(ensemble, 7));
    assert(set__find(ensemble, 0));
    assert(set__find(ensemble, 5));
    assert(set__find(ensemble, 12));
    assert(!set__find(ensemble, 4));
    assert(!set__find(ensemble, 9));
    link->head = LLM_SENTINEL_PTR;
    assert(!set__find(ensemble, 0));
    assert(!set__find(ensemble, 5));
    assert(!set__find(ensemble, 9));
    free(element0);
    free(element1);
    free(element2);
    free(element3);
    free(ensemble->l);
    free(ensemble);
    puts("PASSED");
}

void test_set__add()
{
    printf("%s...", __func__);
    struct set* ensemble = set__empty();
    struct lelement* element0 = malloc(sizeof(struct lelement));
    struct lelement* element1 = malloc(sizeof(struct lelement));
    struct lelement* element2 = malloc(sizeof(struct lelement));
    struct lelement* element3 = malloc(sizeof(struct lelement));
    struct link* link = malloc(sizeof(struct link));
    link->head = element0;
    element0->data = 2;
    element0->next = element1;
    element1->data = 5;
    element1->next = element2;
    element2->data = 7;
    element2->next = element3;
    element3->data = 12;
    element3->next = LLM_SENTINEL_PTR;
    free(ensemble->l);
    ensemble->l = link;
    assert(set__add(ensemble, 2)<0);
    assert(set__add(ensemble, 5)<0);
    assert(set__add(ensemble, 7)<0);
    assert(set__add(ensemble, 12)<0);
    assert(set__add(ensemble, 6)==0);
    assert(set__add(ensemble, 6)<0);
    assert(set__add(ensemble, 1)==0);
    assert(set__add(ensemble, 1)<0);
    free(ensemble->l->head);
    free(element1->next);
    link->head = LLM_SENTINEL_PTR; //link is now empty
    assert(set__add(ensemble, 3)==0);
    assert(set__add(ensemble, 5)==0);
    assert(set__add(ensemble, 3)<0);
    free(ensemble->l->head->next);
    free(ensemble->l->head);
    free(element0);
    free(element1);
    free(element2);
    free(element3);
    free(link);
    free(ensemble);
    puts("PASSED");
}

void test_set__size()
{
    printf("%s...", __func__);
    struct set* ensemble = set__empty();
    struct lelement* element0 = malloc(sizeof(struct lelement));
    struct lelement* element1 = malloc(sizeof(struct lelement));
    struct lelement* element2 = malloc(sizeof(struct lelement));
    struct lelement* element3 = malloc(sizeof(struct lelement));
    struct link* link = malloc(sizeof(struct link));
    link->head = element0;
    element0->data = 2;
    element0->next = element1;
    element1->data = 5;
    element1->next = element2;
    element2->data = 7;
    element2->next = element3;
    element3->data = 12;
    element3->next = LLM_SENTINEL_PTR;
    free(ensemble->l);
    ensemble->l = link;
    assert(set__size(ensemble)==4);
    assert(set__add(ensemble, 6)==0);
    assert(set__size(ensemble)==5);
    assert(set__add(ensemble, 1)==0);
    assert(set__size(ensemble)==6);
    free(ensemble->l->head);
    free(element1->next);
    link->head = LLM_SENTINEL_PTR; //link is now empty
    assert(set__size(ensemble)==0);
    free(element0);
    free(element1);
    free(element2);
    free(element3);
    free(link);
    free(ensemble);
    puts("PASSED");
}


*/

int main () {
    /*
    printf("%s\n", __FILE__);
    puts("LINK :");
    test_llm__is_end_mark();
    test_llm__next();
    test_lnk__empty();
    test_lnk__first();
    test_lnk__add_after();
    test_lnk__remove_after();
    test_find();
    test_set__empty();
    test_set__is_empty();
    test_set__find();
    test_set__add();
    test_set__size();
 */   
    return EXIT_SUCCESS;
}