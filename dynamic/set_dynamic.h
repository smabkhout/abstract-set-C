#ifndef __SET_DYNAMIC_H__
#define __SET_DYNAMIC_H__

#include <stddef.h>

struct set {
  int * s;
  size_t capacity;
  size_t size;
};


#endif