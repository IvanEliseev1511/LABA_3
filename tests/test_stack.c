#include "stack.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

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

static void test_stack_get()
{
    house_t array[3] = {0};

    array[0].year = 2000;
    array[1].year = 2005;
    array[2].year = 2010;

    stack_t *stack = stack_from_array(array, 3);
    assert(stack != NULL);

    const house_t *first = stack_get(stack, 0);
    const house_t *second = stack_get(stack, 1);
    const house_t *third = stack_get(stack, 2);
    const house_t *invalid = stack_get(stack, 3);

    assert(first != NULL);
    assert(second != NULL);
    assert(third != NULL);
    assert(first->year == 2000);
    assert(second->year == 2005);
    assert(third->year == 2010);
    assert(invalid == NULL);
    assert(stack_size(stack) == 3);
    assert(stack_top(stack) == first);

    stack_destroy(stack);
}

static void test_stack_navigation()
{
    house_t array[3] = {0};

    array[0].year = 2000;
    array[1].year = 2005;
    array[2].year = 2010;

    stack_t *stack = stack_from_array(array, 3);
    assert(stack != NULL);

    const house_t *begin = stack_begin(stack);
    const house_t *end = stack_end(stack);
    const house_t *next = stack_next(stack, begin);
    const house_t *prev = stack_prev(stack, end);

    assert(begin != NULL);
    assert(end != NULL);
    assert(next != NULL);
    assert(prev != NULL);
    assert(begin->year == 2000);
    assert(end->year == 2010);
    assert(next->year == 2005);
    assert(prev == next);
    assert(stack_next(stack, end) == NULL);
    assert(stack_prev(stack, begin) == NULL);
    assert(stack_next(stack, NULL) == NULL);
    assert(stack_prev(stack, NULL) == NULL);
    assert(stack_next(stack, &array[0]) == NULL);
    assert(stack_prev(stack, &array[0]) == NULL);
    assert(stack_size(stack) == 3);

    stack_destroy(stack);
}

static void test_stack_insert()
{
    house_t array[2] = {0};
    house_t house = {0};

    array[0].year = 2000;
    array[1].year = 2010;
    house.year = 2005;

    stack_t *stack = stack_from_array(array, 2);
    assert(stack != NULL);

    bool result = stack_insert(stack, 1, &house);

    assert(result);
    assert(stack_size(stack) == 3);
    assert(stack_get(stack, 0)->year == 2000);
    assert(stack_get(stack, 1)->year == 2005);
    assert(stack_get(stack, 2)->year == 2010);

    stack_destroy(stack);
}

static void test_stack_push_back()
{
    house_t array[2] = {0};
    house_t house = {0};

    array[0].year = 2000;
    array[1].year = 2005;
    house.year = 2010;

    stack_t *stack = stack_from_array(array, 2);
    assert(stack != NULL);

    bool result = stack_push_back(stack, &house);

    assert(result);
    assert(stack_size(stack) == 3);
    assert(stack_top(stack)->year == 2000);
    assert(stack_end(stack)->year == 2010);

    stack_destroy(stack);
}

static void test_stack_remove()
{
    house_t array[3] = {0};
    house_t removed;

    array[0].year = 2000;
    array[1].year = 2005;
    array[2].year = 2010;

    stack_t *stack = stack_from_array(array, 3);
    assert(stack != NULL);

    bool result = stack_remove(stack, 1, &removed);

    assert(result);
    assert(removed.year == 2005);
    assert(stack_size(stack) == 2);
    assert(stack_get(stack, 0)->year == 2000);
    assert(stack_get(stack, 1)->year == 2010);

    stack_destroy(stack);
}

static void test_stack_pop_back()
{
    house_t array[2] = {0};
    house_t removed;

    array[0].year = 2000;
    array[1].year = 2010;

    stack_t *stack = stack_from_array(array, 2);
    assert(stack != NULL);

    bool result = stack_pop_back(stack, &removed);

    assert(result);
    assert(removed.year == 2010);
    assert(stack_size(stack) == 1);
    assert(stack_top(stack)->year == 2000);

    stack_destroy(stack);
}

static void test_stack_swap()
{
    house_t array[3] = {0};

    array[0].year = 2000;
    array[1].year = 2005;
    array[2].year = 2010;

    stack_t *stack = stack_from_array(array, 3);
    assert(stack != NULL);

    bool result = stack_swap(stack, 0, 2);

    assert(result);
    assert(stack_size(stack) == 3);
    assert(stack_get(stack, 0)->year == 2010);
    assert(stack_get(stack, 1)->year == 2005);
    assert(stack_get(stack, 2)->year == 2000);

    result = stack_swap(stack, 2, 0);

    assert(result);
    assert(stack_get(stack, 0)->year == 2000);
    assert(stack_get(stack, 2)->year == 2010);

    result = stack_swap(stack, 1, 1);

    assert(result);
    assert(stack_get(stack, 1)->year == 2005);

    stack_destroy(stack);
}

static void test_stack_to_array()
{
    house_t array[3] = {0};

    array[0].year = 2000;
    array[1].year = 2005;
    array[2].year = 2010;

    stack_t *stack = stack_from_array(array, 3);
    assert(stack != NULL);

    house_t *result = stack_to_array(stack);

    assert(result != NULL);
    assert(house_compare(&result[0], &array[0]) == 0);
    assert(house_compare(&result[1], &array[1]) == 0);
    assert(house_compare(&result[2], &array[2]) == 0);
    assert(stack_size(stack) == 3);
    assert(stack_top(stack)->year == 2000);

    free(result);
    stack_destroy(stack);
}

static void test_stack_from_array()
{
    house_t array[3] = {0};

    array[0].year = 2000;
    array[1].year = 2005;
    array[2].year = 2010;

    stack_t *stack = stack_from_array(array, 3);

    assert(stack != NULL);
    assert(stack_size(stack) == 3);

    for (size_t i = 0; i < 3; i++)
        assert(house_compare(stack_get(stack, i), &array[i]) == 0);

    stack_destroy(stack);
}

static void test_stack_invalid_index()
{
    house_t house = {0};

    stack_t *stack = stack_from_array(&house, 1);
    assert(stack != NULL);

    bool inserted = stack_insert(stack, 2, &house);
    bool removed = stack_remove(stack, 1, NULL);
    bool swapped = stack_swap(stack, 0, 1);
    bool inserted_null = stack_insert(stack, 0, NULL);

    assert(!inserted);
    assert(!removed);
    assert(!swapped);
    assert(!inserted_null);
    assert(stack_size(stack) == 1);

    stack_destroy(stack);
}

static void test_stack_empty_methods()
{
    stack_t *stack = stack_create();
    assert(stack != NULL);

    const house_t *begin = stack_begin(stack);
    const house_t *end = stack_end(stack);
    const house_t *element = stack_get(stack, 0);
    house_t *array = stack_to_array(stack);
    bool removed = stack_pop_back(stack, NULL);

    assert(begin == NULL);
    assert(end == NULL);
    assert(element == NULL);
    assert(array == NULL);
    assert(!removed);
    assert(stack_is_empty(stack));

    stack_destroy(stack);
}

static void test_stack_from_empty_array()
{
    stack_t *stack = stack_from_array(NULL, 0);
    stack_t *invalid = stack_from_array(NULL, 1);

    assert(stack != NULL);
    assert(stack_is_empty(stack));
    assert(invalid == NULL);

    stack_destroy(stack);
}

static void test_stack_insert_empty()
{
    stack_t *stack = stack_create();
    assert(stack != NULL);

    house_t house = {0};
    house.year = 2000;

    bool inserted = stack_insert(stack, 0, &house);

    assert(inserted);
    assert(stack_size(stack) == 1);
    assert(stack_top(stack)->year == 2000);

    stack_destroy(stack);
}
static void test_stack_read(void)
{
    house_t array[3] = {0};

    array[0].year = 1980;
    array[1].year = 2000;
    array[2].year = 2020;

    stack_t *stack = stack_from_array(array, 3);
    house_t result;

    assert(stack != NULL);

    for (size_t i = 0; i < 3; i++) {
        bool success = stack_read(stack, i, &result);

        assert(success);
        assert(house_compare(&result, &array[i]) == 0);
    }

    stack_destroy(stack);
}

static void test_stack_read_preserves_order(void)
{
    house_t array[3] = {0};

    array[0].year = 1980;
    array[1].year = 2000;
    array[2].year = 2020;

    stack_t *stack = stack_from_array(array, 3);
    house_t result;

    assert(stack != NULL);

    bool success = stack_read(stack, 2, &result);

    assert(success);
    assert(stack_size(stack) == 3);

    for (size_t i = 0; i < 3; i++) {
        assert(stack_pop(stack, &result));
        assert(house_compare(&result, &array[i]) == 0);
    }

    assert(stack_is_empty(stack));

    stack_destroy(stack);
}

static void test_stack_read_invalid_arguments(void)
{
    stack_t *stack = stack_create();
    house_t house = {0};
    house_t result = {0};

    assert(stack != NULL);

    assert(!stack_read(stack, 0, &result));
    assert(stack_push(stack, &house));

    assert(!stack_read(stack, 1, &result));
    assert(!stack_read(stack, 0, NULL));
    assert(!stack_read(NULL, 0, &result));
    assert(stack_size(stack) == 1);

    stack_destroy(stack);
}

int main() {
    test_stack_create();
    test_stack_push();
    test_stack_pop();
    test_stack_pop_empty();
    test_stack_clear();
    test_stack_pop_null();
    test_stack_destroy_null();
    test_stack_get();
    test_stack_navigation();
    test_stack_insert();
    test_stack_push_back();
    test_stack_remove();
    test_stack_pop_back();
    test_stack_swap();
    test_stack_to_array();
    test_stack_from_array();
    test_stack_invalid_index();
    test_stack_empty_methods();
    test_stack_from_empty_array();
    test_stack_insert_empty();
    test_stack_read();
    test_stack_read_preserves_order();
    test_stack_read_invalid_arguments();

    printf("All stack tests passed.\n");

    return 0;
}