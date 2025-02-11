#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "set_sentinel.h"
/*
static void test_set__remove_with_shift (void) {
  printf("%s", __func__);
  
  struct set st = {{1,2,3,4, SET__BOUND}};

  set__remove(&st, 3);
  assert(st.s[0] == 1);
  assert(st.s[1] == 2);
  assert(st.s[2] == 4);
  assert(st.s[3] == SET__BOUND);

  set__remove(&st, 4);
  assert(st.s[0] == 1);
  assert(st.s[1] == 2);
  assert(st.s[2] == SET__BOUND);

  set__remove(&st, 1);
  assert(st.s[0] == 2);
  assert(st.s[1] == SET__BOUND);

  set__remove(&st, 2);
  assert(st.s[0] == SET__BOUND);

  printf("\tOK\n");
  
  
  printf("\tnot yet\n");
}

void test_find()
{
  printf("%s...", __func__);
  int s[] = {1,2,8,24, SET__BOUND, 5};
  assert(find(s, 3) == 2);
  assert(find(s, 8) == 2);
  assert(find(s, 24) == 3);
  assert(find(s, 1) == 0);
  assert(find(s, 30) == 4);
  assert(find(s, 5) == 2);
  puts("PASSED");
}

void test_shift_right()
{
  printf("%s...", __func__);
  int s[] = {1,2,8,12,16,24,30,50, SET__BOUND, 5};
  shift_right(s, 3);
  assert(s[5]==16);
  assert(s[8]==50);
  assert(s[9]==SET__BOUND);
  assert(s[1]==2);
  assert(s[0]==1);
  puts("PASSED");
}

void test_shift_left()
{
  printf("%s...", __func__);
  int s[] = {1,2,8,12,16,24,30,50, SET__BOUND, 5};
  shift_left(s, 4);
  assert(s[3]==16);
  assert(s[4]==24);
  assert(s[5]==30);
  assert(s[7]==SET__BOUND);
  assert(s[1]==2);
  assert(s[0]==1);
  puts("PASSED");
}

void test_set__empty()
{
  printf("%s...", __func__);
  struct set* ensemble = set__empty();
  assert(ensemble->s[0] == SET__BOUND);
  free(ensemble);
  puts("PASSED");
}

void test_set__is_empty()
{
  printf("%s...", __func__);
  struct set* ensemble = set__empty();
  assert(set__is_empty(ensemble));
  struct set st = {{1,2,3,4, SET__BOUND}};
  assert(!set__is_empty(&st));
  free(ensemble);
  puts("PASSED");
}

void test_set__find()
{
  printf("%s...", __func__);
  struct set st = {{1,2,3,4, SET__BOUND, 7,8,10,12}};
  assert(set__find(&st, 3));
  assert(set__find(&st, 4));
  assert(!set__find(&st, 10));
  assert(!set__find(&st, 7));
  assert(set__find(&st, 1));
  puts("PASSED");
}

void test_set__size()
{
  printf("%s...", __func__);
  struct set st = {{1,2,3,4, SET__BOUND, 7,8,10,12,SET__CANARY}};
  assert(set__size(&st)==4);
  struct set se = {{1, SET__BOUND,12}};
  assert(set__size(&se)==1);
  struct set* ensemble = set__empty();
  assert(set__size(ensemble)==0);
  free(ensemble);
  puts("PASSED");
}

void test_set__add()
{
  printf("%s...", __func__);
  struct set st = {{1,4,7,15, SET__BOUND, 7,8,10,12,SET__CANARY}};
  assert(set__add(&st, 4)<0);
  assert(set__add(&st, 15)<0);
  assert(set__add(&st, 8)==0);
  assert(st.s[3]==8);
  assert(st.s[4]==15);
  puts("PASSED");
}

void test_set__remove()
{
  printf("%s...", __func__);
  struct set st = {{1,4,7,15, SET__BOUND, 7,8,10,12}};
  assert(set__remove(&st, 4)==0);
  assert(st.s[1]==7);
  assert(set__remove(&st, 15)==0);
  assert(st.s[2]==SET__BOUND);
  assert(set__remove(&st, 10)<0);
  assert(set__remove(&st, 20)<0);
  puts("PASSED");
}
*/
int main () {
  /*
  printf("%s\n", __FILE__);
  test_find();
  test_shift_right();
  test_shift_left();
  test_set__empty();
  test_set__is_empty();
  test_set__find();
  test_set__size();
  test_set__add();
  test_set__remove();

  test_set__remove_with_shift();
  */
  return 0;
}
