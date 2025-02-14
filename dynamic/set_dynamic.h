#ifndef __SET_DYNAMIC_H__
#define __SET_DYNAMIC_H__

#include <stddef.h>
#include <stdlib.h>

struct set {
  void** s;
  size_t capacity;
  size_t size;
  int (*cmp)(const void*, const void*);
  void * (*copy)(void const *);
  void (*del)(void *);
  void** cursor;
};

#include "set.h"

// returns the first position p in s such that s[p]>=c
// or size if no such p exists
size_t find(void* const s[], size_t size, void* c, int (*cmp)(const void*, const void*));

// moves elements in s[begin..end[ to s[begin+1..end+1[
// assuming all indices are valid, s[begin] is left unchanged
void shift_right(void* s[], size_t begin, size_t end);

// moves elements in s[begin..end[ tp [begin-1..end-1[
// assuming all indices are valid, s[end-1] is left unchanged
void shift_left(void* s[], size_t begin, size_t end);

void set__cursor_init(struct set* se);

void set__cursor_next(struct set* se);

void* set__cursor_get(const struct set* se);

int set__cursor_valid(const struct set* se);

#endif //__SET_DYNAMIC_H__