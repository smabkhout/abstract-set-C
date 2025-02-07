#include <assert.h>
#include <stdio.h>

#include "set.h"

static void test_create_set(void) {
  printf("%s", __func__);
  
  struct set * st = set__empty();

  assert(set__is_empty(st));
  assert(set__size(st) == 0);
  assert(! set__find(st, 11));

  assert(set__remove(st, 78) != 0);

  set__free(st);

  printf("\tOK\n");
}


static void test_set_add_elements(void) {
  printf("%s", __func__);
  
  struct set * st = set__empty();

  assert(set__add(st, 5)==0);
  assert(set__find(st, 5));
  assert(set__add(st, 6)==0);
  assert(set__find(st, 6));
  assert(set__add(st, 2)==0);
  assert(set__find(st, 2));
  assert(set__add(st, 5)!=0);
  assert(set__find(st, 5));
  assert(set__add(st, 1)==0);
  assert(set__find(st, 1));
  assert(set__add(st, 42)==0);
  assert(set__find(st, 42));


  set__free(st);

  printf("\tOK\n");
}

static void test_set_add_same_element(void) {
  printf("%s", __func__);
  
  struct set * st = set__empty();

  assert(set__add(st, 5)==0);
  assert(set__find(st, 5));
  assert(set__add(st, 5)<0);
  assert(set__find(st, 5));
  assert(set__add(st, 5)<0);
  assert(set__find(st, 5));


  set__free(st);

  printf("\tOK\n");
}


int main(void) {
  printf("%s\n", __FILE__);

  test_create_set();
  test_set_add_elements();
  test_set_add_same_element();

  return 0;
}
