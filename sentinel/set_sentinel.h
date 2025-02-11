#ifndef __SET_SENTINEL_H__
#define __SET_SENTINEL_H__

#include<stddef.h>

#ifndef SET__SIZE
#define SET__SIZE 10
#endif

#ifndef SET__CANARY
#define SET__CANARY ((void*) 0xdeadbeef)
#endif

#define SET__BOUND ((void*) 0x1)  // sentinel

struct set {
  void* s[SET__SIZE];
  int (*dcmp)(const void*, const void*);
  void * (*dcopy)(void const *);
  void (*dfree)(void *);
};

#include "set.h"

// returns the first position p in s such that s[p]>=c if any, or
// the position of SET__BOUND otherwise.
size_t find(void* const s[], void* c, int (*dcmp)(const void*, const void*));

// moves all elements in s starting from position begin and up to
// SET__BOUND included, one position to the right.
// The value in s[begin] is left unchanged.
void shift_right(void* s[], size_t begin);

// moves all elements in s starting from position begin and up to
// SET__BOUND included, one position to the left. 
void shift_left(void* s[], size_t begin);

#endif //__SET_SENTINEL_H__
