#include <assert.h>
#include <stdio.h>

#include "set_dynamic.h"
/*
void test_find()
{
  printf("%s...", __func__);
  int s[] = {1,2,8,13,20,35,60};
  assert(find(s, 7, 8) == 2);
  assert(find(s, 7, 13) == 3);
  assert(find(s, 7, 35) == 5);
  assert(find(s, 7, 0) == 0);
  assert(find(s, 7, 70) == 7);
  assert(find(s, 7, -1) == 7);
  puts("PASSED");
}

void test_shift_right()
{
  printf("%s...", __func__);
  int s[] = {1,2,8,13,20,35,60};
  shift_right(s, 2, 5);
  assert(s[0]==1);
  assert(s[1]==2);
  assert(s[2]==8);
  assert(s[3]==8);
  assert(s[4]==13);
  assert(s[5]==20);
  assert(s[6]==60);
  puts("PASSED");
}

void test_shift_left()
{
  printf("%s...", __func__);
  int s[] = {1,2,8,13,20,35,60};
  shift_left(s, 2, 5);
  assert(s[0]==1);
  assert(s[1]==8);
  assert(s[2]==13);
  assert(s[3]==20);
  assert(s[4]==20);
  assert(s[5]==35);
  assert(s[6]==60);
  puts("PASSED");
}

void test_set__empty()
{
  printf("%s...", __func__);
  struct set* ensemble = set__empty();
  assert(ensemble->s == NULL);
  assert(ensemble->capacity == 0);
  assert(ensemble->size == 0);
  free(ensemble);
  puts("PASSED");
}

void test_set__is_empty()
{
  printf("%s...", __func__);
  struct set* ensemble = set__empty();
  assert(set__is_empty(ensemble));
  free(ensemble);
  int* s = malloc(8*sizeof(int));
  s[0] = 1;
  s[1] = 2;
  s[2] = 8;
  s[3] = 13;
  s[4] = 20;
  s[5] = 35;
  s[6] = 60;
  struct set st = {s, 7, 8};
  assert(!set__is_empty(&st));
  free(s);
  puts("PASSED");
}

void test_set__find()
{
  printf("%s...", __func__);
  int* s = malloc(8*sizeof(int));
  s[0] = 1;
  s[1] = 2;
  s[2] = 8;
  s[3] = 13;
  s[4] = 20;
  s[5] = 35;
  s[6] = 60;
  struct set st = {s, 7, 8};
  assert(set__find(&st, 2));
  assert(set__find(&st, 8));
  assert(!set__find(&st, 10));
  assert(!set__find(&st, 7));
  assert(set__find(&st, 60));
  free(s);
  puts("PASSED");
}

void test_set__add()
{
  printf("%s...", __func__);
  int* s = malloc(8*sizeof(int));
  s[0] = 1;
  s[1] = 2;
  s[2] = 8;
  s[3] = 13;
  s[4] = 20;
  s[5] = 35;
  s[6] = 60;
  struct set st = {s, .capacity=8, .size=7};
  assert(set__add(&st, 7)==0);
  assert(st.s[2]==7);
  assert(set__add(&st, 7)!=0);
  assert(st.s[2]==7);
  assert(set__add(&st, 35)!=0);
  assert(set__add(&st, 25)==0);
  assert(st.s[6]==25);
  assert(st.capacity == 16);
  assert(st.size == 9);
  struct set* vide = set__empty();
  assert(set__add(vide, 7)==0);
  assert(vide->s[0]==7);
  free(vide->s);
  free(vide);
  free(st.s);
  puts("PASSED");
}

void test_set__remove()
{
  printf("%s...", __func__);
  int* s = malloc(8*sizeof(int));
  s[0] = 1;
  s[1] = 2;
  s[2] = 8;
  s[3] = 13;
  s[4] = 20;
  s[5] = 35;
  s[6] = 60;
  struct set st = {s, .capacity=8, .size=7};
  assert(set__remove(&st, 7)<0);
  assert(set__remove(&st, 8)==0);
  assert(st.s[2]==13);
  assert(set__remove(&st, 13)==0);
  assert(set__remove(&st, 20)==0);
  assert(st.s[0]==1);
  assert(st.s[1]==2);
  assert(st.s[2]==35);
  assert(st.s[3]==60);
  assert(st.capacity == 4);
  assert(st.size == 4);
  struct set* vide = set__empty();
  assert(set__remove(vide, 7)<0);
  free(vide);
  free(st.s);

  puts("PASSED");
}

void test_set__size()
{
  printf("%s...", __func__);
  int* s = malloc(8*sizeof(int));
  s[0] = 1;
  s[1] = 2;
  s[2] = 8;
  s[3] = 13;
  s[4] = 20;
  s[5] = 35;
  s[6] = 60;
  struct set st = {s, .capacity=8, .size=7};
  assert(set__size(&st)==7);
  struct set* ensemble = set__empty();
  assert(set__size(ensemble)==0);
  free(ensemble);
  free(st.s);
  puts("PASSED");
}

void test_set__free()
{
  printf("%s...", __func__);
  int* s = malloc(8*sizeof(int));
  s[0] = 1;
  s[1] = 2;
  s[2] = 8;
  s[3] = 13;
  s[4] = 20;
  s[5] = 35;
  s[6] = 60;
  struct set* st = set__empty();
  st->s = s;
  st->capacity = 8;
  st->size = 7;
  set__free(st);
  struct set* ensemble = set__empty();
  set__free(ensemble);
  puts("PASSED");
}
*/
int main () {
  /*
  printf("%s\n", __FILE__);
  puts("DYNAMIC :");
  test_find();
  test_shift_right();
  test_shift_left();
  test_set__empty();
  test_set__is_empty();
  test_set__find();
  test_set__add();
  test_set__remove();
  test_set__size();
  test_set__free();
  */
  return 0;
}
