#ifndef SORTINGS_H
#define SORTINGS_H

#include "stack.h"

typedef int (*comparator_t)(const house_t *, const house_t *);

bool selection_sort(stack_t *stack, comparator_t compare);
bool heap_sort(stack_t *stack, comparator_t compare);

#endif
