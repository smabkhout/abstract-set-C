#include <assert.h>
#include <stdio.h>

#include "set.h"
/*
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
  assert(set__add(st, 1)==0);
  assert(set__find(st, 1));
  assert(set__add(st, 42)==0);
  assert(set__find(st, 42));
  assert(set__add(st, 5)!=0);
  assert(set__find(st, 5));
  assert(set__add(st, 5)<0);
  assert(set__find(st, 5));
  assert(set__add(st, 5)<0);
  assert(set__find(st, 5));
  assert(set__add(st, 5)<0);
  assert(set__find(st, 5));


  set__free(st);

  printf("\tOK\n");
}

int pair(int x)
{
    return x%2 ==0;
}

int le3(int x)
{
    return x<=3;
}

int multiple10(int x)
{
    return x%10==0;
}


static void test_set_filter(void) {
  printf("%s", __func__);
  
  struct set * st = set__empty();

  for (size_t i = 0; i<10; ++i)
  {
    set__add(st, i);
  }

  struct set* nb_pairs = set__filter(st, pair);
  struct set* nb_inf3 = set__filter(st, le3);
  struct set* nb_mul10 = set__filter(st, multiple10);
  for (int i = 0; i<10; i+=2)
  {
    assert(set__find(nb_pairs, i));
    assert(!set__find(nb_pairs, i+1));
  }
  for (int i = 0; i<10; i+=10)
  {
    assert(set__find(nb_mul10, i));
    assert(!set__find(nb_mul10, i+1));
  }
  assert(set__find(nb_inf3, 0));
  assert(set__find(nb_inf3, 1));
  assert(set__find(nb_inf3, 2));
  assert(set__find(nb_inf3, 3));
  assert(!set__find(nb_inf3, 5));
  assert(!set__find(nb_inf3, 4));

  set__free(st);
  set__free(nb_pairs);
  set__free(nb_inf3);
  set__free(nb_mul10);

  printf("\tOK\n");
}
*/
int main(void) {
  /*
  printf("%s\n", __FILE__);

  test_create_set();
  test_set_add_elements();
  test_set_filter();
  */
  return 0;
}
