#include <assert.h>
#include <stdio.h>

#include "set_sentinel.h"

static void test_set__remove_with_shift (void) {
  printf("%s", __func__);
  /*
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
  */
  
  printf("\tnot yet\n");
}

void test_find()
{
  int s[] = {1,2,8,24, SET__BOUND, 5};

  assert(find(s, 3) == 2);
  assert(find(s, 8) == 2);
  assert(find(s, 24) == 3);
  assert(find(s, 1) == 0);
  assert(find(s, 30) == 4);
  assert(find(s, 5) == 2);
  puts("test_find PASSED");
}

void test_shift_right()
{
  int s[] = {1,2,8,12,16,24,30,50, SET__BOUND, 5};
  
  shift_right(s, 3);
  assert(s[5]==16);
  assert(s[8]==50);
  assert(s[9]==SET__BOUND);
  assert(s[1]==2);
  assert(s[0]==1);
  puts("test_shift_right PASSED");
}

void test_shift_left()
{
  int s[] = {1,2,8,12,16,24,30,50, SET__BOUND, 5};
  
  shift_left(s, 4);
  assert(s[4]==24);
  assert(s[5]==30);
  assert(s[7]==SET__BOUND);
  assert(s[1]==2);
  assert(s[0]==1);
  puts("test_shift_left PASSED");
}

int main () {
  printf("%s\n", __FILE__);
  puts("test_find() :");
  test_find();
  test_shift_right();
  test_shift_left();

  test_set__remove_with_shift();
  return 0;
}
