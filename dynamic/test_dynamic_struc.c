#include <assert.h>
#include <stdio.h>

#include "set_dynamic.h"

void test_find()
{
  int s[] = {1,2,8,13,20,35,60};
  assert(find(s, 7, 8) == 2);
  assert(find(s, 7, 13) == 3);
  assert(find(s, 7, 35) == 5);
  assert(find(s, 7, 0) == 0);
  assert(find(s, 7, 70) == 7);
  assert(find(s, 7, -1) == 7);
  puts("test_find PASSED");
}

void test_shift_right()
{
  int s[] = {1,2,8,13,20,35,60};
  shift_right(s, 2, 5);
  assert(s[0]==1);
  assert(s[1]==2);
  assert(s[2]==8);
  assert(s[3]==8);
  assert(s[4]==13);
  assert(s[5]==20);
  assert(s[6]==60);
  puts("test_shift_right PASSED");
}

void test_shift_left()
{
  int s[] = {1,2,8,13,20,35,60};
  shift_left(s, 2, 5);
  assert(s[0]==1);
  assert(s[1]==8);
  assert(s[2]==13);
  assert(s[3]==20);
  assert(s[4]==20);
  assert(s[5]==35);
  assert(s[6]==60);
  puts("test_shift_left PASSED");
}

int main () {
  printf("%s\n", __FILE__);
  puts("DYNAMIC :");
  test_find();
  test_shift_right();
  test_shift_left();

  return 0;
}
