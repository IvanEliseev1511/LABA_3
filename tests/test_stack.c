#include "stack.h"
#include <assert.h>
#include <stdio.h>

static void test_stack_create()
{
    stack_t *stack = stack_create();

    assert(stack != NULL);
    assert(stack_size(stack) == 0);
    assert(stack_is_empty(stack));
    assert(stack_top(stack) == NULL);

    stack_destroy(stack);
}

static void test_stack_push()
{
    stack_t *stack = stack_create();
    house_t house = {0};
    house.year = 2000;

    bool result = stack_push(stack, &house);

    assert(result);
    assert(stack_size(stack) == 1);
    assert(!stack_is_empty(stack));
    assert(stack_top(stack)->year == 2000);

    stack_destroy(stack);
}

static void test_stack_pop()
{
    stack_t *stack = stack_create();
    house_t a = {0};
    house_t b = {0};
    house_t result;

    a.year = 2000;
    b.year = 2010;

    assert(stack_push(stack, &a));
    assert(stack_push(stack, &b));

    bool success = stack_pop(stack, &result);

    assert(success);
    assert(house_compare(&result, &b) == 0);
    assert(stack_size(stack) == 1);
    assert(house_compare(stack_top(stack), &a) == 0);

    stack_destroy(stack);
}

static void test_stack_pop_empty()
{
    stack_t *stack = stack_create();
    house_t result;

    bool success = stack_pop(stack, &result);

    assert(!success);
    assert(stack_is_empty(stack));

    stack_destroy(stack);
}

static void test_stack_clear()
{
    stack_t *stack = stack_create();
    house_t house = {0};

    assert(stack_push(stack, &house));
    assert(stack_push(stack, &house));

    stack_clear(stack);

    assert(stack_size(stack) == 0);
    assert(stack_is_empty(stack));
    assert(stack_top(stack) == NULL);

    stack_destroy(stack);
}

static void test_stack_pop_null()
{
    stack_t *stack = stack_create();
    house_t house = {0};

    assert(stack_push(stack, &house));

    bool result = stack_pop(stack, NULL);

    assert(result);
    assert(stack_is_empty(stack));

    stack_destroy(stack);
}

static void test_stack_destroy_null()
{
    stack_destroy(NULL);
}

int main()
{
    test_stack_create();
    test_stack_push();
    test_stack_pop();
    test_stack_pop_empty();
    test_stack_clear();
    test_stack_pop_null();
    test_stack_destroy_null();

    printf("All stack tests passed.\n");

    return 0;
}