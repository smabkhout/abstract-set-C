#ifndef __SET_DYNAMIC_H__
#define __SET_DYNAMIC_H__

#include <stddef.h>
#include <stdlib.h>

struct set {
  int * s;
  size_t capacity;
  size_t size;
};

#include "set.h"

// returns the first position p in s such that s[p]>=c
// or size if no such p exists
size_t find(int const s[], size_t size, int c);

// moves elements in s[begin..end[ to s[begin+1..end+1[
// assuming all indices are valid, s[begin] is left unchanged
void shift_right(int s[], size_t begin, size_t end);

// moves elements in s[begin..end[ tp [begin-1..end-1[
// assuming all indices are valid, s[end-1] is left unchanged
void shift_left(int s[], size_t begin, size_t end);




#endif //__SET_DYNAMIC_H__