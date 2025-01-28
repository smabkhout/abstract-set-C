#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "link.h"

void test_llm__is_end_mark()
{
    const struct lelement element = {.data=10, .next=LLM_SENTINEL_PTR};
    assert(llm__is_end_mark(LLM_SENTINEL_PTR)==1);
    assert(llm__is_end_mark(&element)==0);
    puts("test_llm__is_end_mark PASSED");
}

void test_llm__next()
{
    const struct lelement element1 = {.data=10, .next=LLM_SENTINEL_PTR};
    const struct lelement element2 = {.data=5, .next=(struct lelement*) &element1};
    assert(llm__next(&element1)==LLM_SENTINEL_PTR);
    assert(llm__next(&element2)==&element1);
    puts("test_llm__next PASSED");
}

int main () {
  printf("%s\n", __FILE__);
  puts("LINK :");
  test_llm__is_end_mark();
  test_llm__next();

  return EXIT_SUCCESS;
}