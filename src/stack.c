#include "stack.h"
#include <stdlib.h>
#include <stdint.h>

typedef struct stack_node {
    house_t data;
    struct stack_node *next;
} stack_node_t;

struct stack {
    stack_node_t *top;
    size_t size;
};

stack_t *stack_create(void)
{
    stack_t *stack = malloc(sizeof(stack_t));

    if (stack == NULL)
        return NULL;

    stack->top = NULL;
    stack->size = 0;

    return stack;
}

size_t stack_size(const stack_t *stack)
{
    return stack->size;
}

bool stack_is_empty(const stack_t *stack)
{
    return stack->size == 0;
}

bool stack_push(stack_t *stack, const house_t *house)
{
    stack_node_t *node = malloc(sizeof(stack_node_t));

    if (node == NULL)
        return false;

    node->data = *house;
    node->next = stack->top;

    stack->top = node;
    stack->size++;

    return true;
}

bool stack_pop(stack_t *stack, house_t *house)
{
    if (stack_is_empty(stack))
        return false;

    stack_node_t *node = stack->top;

    if (house != NULL)
        *house = node->data;

    stack->top = node->next;
    stack->size--;

    free(node);

    return true;
}

const house_t *stack_top(const stack_t *stack)
{
    if (stack_is_empty(stack))
        return NULL;

    return &stack->top->data;
}

void stack_clear(stack_t *stack)
{
    while (!stack_is_empty(stack))
        stack_pop(stack, NULL);
}

void stack_destroy(stack_t *stack)
{
    if (stack == NULL)
        return;

    stack_clear(stack);
    free(stack);
}

static void stack_move_top(stack_t *from, stack_t *to)
{
    stack_node_t *node = from->top;

    from->top = node->next;
    from->size--;

    node->next = to->top;
    to->top = node;
    to->size++;
}

static void stack_restore(stack_t *stack, stack_t *temp)
{
    while (!stack_is_empty(temp))
        stack_move_top(temp, stack);
}

const house_t *stack_get(stack_t *stack, size_t index)
{
    if (index >= stack_size(stack))
        return NULL;

    stack_t temp = {0};

    for (size_t i = 0; i < index; i++)
        stack_move_top(stack, &temp);

    const house_t *result = stack_top(stack);

    stack_restore(stack, &temp);

    return result;
}
bool stack_read(stack_t *stack, size_t index, house_t *house)
{
    if (stack == NULL || house == NULL)
        return false;

    if (index >= stack_size(stack))
        return false;

    stack_t temp = {0};

    for (size_t i = 0; i < index; i++)
        stack_move_top(stack, &temp);

    *house = *stack_top(stack);

    stack_restore(stack, &temp);

    return true;
}

const house_t *stack_begin(stack_t *stack)
{
    return stack_top(stack);
}

const house_t *stack_end(stack_t *stack)
{
    if (stack_is_empty(stack))
        return NULL;

    return stack_get(stack, stack_size(stack) - 1);
}

const house_t *stack_next(stack_t *stack, const house_t *house)
{
    if (house == NULL)
        return NULL;

    stack_t temp = {0};
    const house_t *result = NULL;

    while (!stack_is_empty(stack)) {
        if (stack_top(stack) == house) {
            stack_move_top(stack, &temp);
            result = stack_top(stack);
            break;
        }

        stack_move_top(stack, &temp);
    }

    stack_restore(stack, &temp);

    return result;
}

const house_t *stack_prev(stack_t *stack, const house_t *house)
{
    if (house == NULL)
        return NULL;

    stack_t temp = {0};
    const house_t *result = NULL;

    while (!stack_is_empty(stack)) {
        if (stack_top(stack) == house) {
            result = stack_top(&temp);
            break;
        }

        stack_move_top(stack, &temp);
    }

    stack_restore(stack, &temp);

    return result;
}

bool stack_insert(stack_t *stack, size_t index, const house_t *house)
{
    if (index > stack_size(stack) || house == NULL)
        return false;

    stack_t temp = {0};

    for (size_t i = 0; i < index; i++)
        stack_move_top(stack, &temp);

    bool result = stack_push(stack, house);

    stack_restore(stack, &temp);

    return result;
}

bool stack_push_back(stack_t *stack, const house_t *house)
{
    return stack_insert(stack, stack_size(stack), house);
}

bool stack_remove(stack_t *stack, size_t index, house_t *house)
{
    if (index >= stack_size(stack))
        return false;

    stack_t temp = {0};

    for (size_t i = 0; i < index; i++)
        stack_move_top(stack, &temp);

    bool result = stack_pop(stack, house);

    stack_restore(stack, &temp);

    return result;
}

bool stack_pop_back(stack_t *stack, house_t *house)
{
    if (stack_is_empty(stack))
        return false;

    return stack_remove(stack, stack_size(stack) - 1, house);
}

bool stack_swap(stack_t *stack, size_t first, size_t second)
{
    if (first >= stack_size(stack) || second >= stack_size(stack))
        return false;

    if (first == second)
        return true;

    if (first > second) {
        size_t index = first;
        first = second;
        second = index;
    }

    stack_t temp = {0};

    for (size_t i = 0; i < first; i++)
        stack_move_top(stack, &temp);

    house_t a = *stack_top(stack);

    for (size_t i = first; i < second; i++)
        stack_move_top(stack, &temp);

    house_t b = *stack_top(stack);
    stack->top->data = a;

    for (size_t i = second; i > first; i--)
        stack_move_top(&temp, stack);

    stack->top->data = b;

    stack_restore(stack, &temp);

    return true;
}

house_t *stack_to_array(stack_t *stack)
{
    size_t size = stack_size(stack);

    if (size == 0 || size > SIZE_MAX / sizeof(house_t))
        return NULL;

    house_t *array = malloc(size * sizeof(house_t));

    if (array == NULL)
        return NULL;

    stack_t temp = {0};

    for (size_t i = 0; i < size; i++) {
        array[i] = *stack_top(stack);
        stack_move_top(stack, &temp);
    }

    stack_restore(stack, &temp);

    return array;
}

stack_t *stack_from_array(const house_t *array, size_t size)
{
    if (array == NULL && size != 0)
        return NULL;

    stack_t *stack = stack_create();

    if (stack == NULL)
        return NULL;

    for (size_t i = size; i > 0; i--) {
        if (!stack_push(stack, &array[i - 1])) {
            stack_destroy(stack);
            return NULL;
        }
    }

    return stack;
}
