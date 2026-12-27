#ifndef STACK_H
#define STACK_H

#include <stddef.h>
#include <stdbool.h>
#include "house.h"

typedef struct stack stack_t;

stack_t *stack_create(void);
size_t stack_size(const stack_t *stack);
bool stack_is_empty(const stack_t *stack);

bool stack_push(stack_t *stack, const house_t *house);
bool stack_pop(stack_t *stack, house_t *house);
const house_t *stack_top(const stack_t *stack);

void stack_clear(stack_t *stack);
void stack_destroy(stack_t *stack);

const house_t *stack_get(stack_t *stack, size_t index);
bool stack_read(stack_t *stack, size_t index, house_t *house);
const house_t *stack_begin(stack_t *stack);
const house_t *stack_end(stack_t *stack);
const house_t *stack_next(stack_t *stack, const house_t *house);
const house_t *stack_prev(stack_t *stack, const house_t *house);

bool stack_push_back(stack_t *stack, const house_t *house);
bool stack_insert(stack_t *stack, size_t index, const house_t *house);

bool stack_pop_back(stack_t *stack, house_t *house);
bool stack_remove(stack_t *stack, size_t index, house_t *house);

bool stack_swap(stack_t *stack, size_t first, size_t second);

house_t *stack_to_array(stack_t *stack);
stack_t *stack_from_array(const house_t *array, size_t size);

#endif