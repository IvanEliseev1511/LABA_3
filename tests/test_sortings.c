#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "sortings.h"

typedef bool (*sorting_t)(stack_t *, comparator_t);

static house_t create_house(int year)
{
    house_t house = {
        "PIK",
        "Arbat",
        HOUSE_PANEL,
        year,
        true,
        false,
        120,
        16,
        55.5
    };

    return house;
}

static int compare_descending(const house_t *a, const house_t *b)
{
    return house_compare(b, a);
}

static void test_sort_ascending(sorting_t sort)
{
    house_t array[] = {
        create_house(2020),
        create_house(1980),
        create_house(2010),
        create_house(1950),
        create_house(2000)
    };

    int expected[] = {1950, 1980, 2000, 2010, 2020};

    stack_t *stack = stack_from_array(array, 5);

    assert(stack != NULL);

    bool result = sort(stack, house_compare);

    assert(result);
    assert(stack_size(stack) == 5);

    for (size_t i = 0; i < 5; i++)
        assert(stack_get(stack, i)->year == expected[i]);

    stack_destroy(stack);
}

static void test_sort_descending(sorting_t sort)
{
    house_t array[] = {
        create_house(1980),
        create_house(2020),
        create_house(1950),
        create_house(2010),
        create_house(2000)
    };

    int expected[] = {2020, 2010, 2000, 1980, 1950};

    stack_t *stack = stack_from_array(array, 5);

    assert(stack != NULL);

    bool result = sort(stack, compare_descending);

    assert(result);
    assert(stack_size(stack) == 5);

    for (size_t i = 0; i < 5; i++)
        assert(stack_get(stack, i)->year == expected[i]);

    stack_destroy(stack);
}

static void test_sort_empty(sorting_t sort)
{
    stack_t *stack = stack_create();

    assert(stack != NULL);

    bool result = sort(stack, house_compare);

    assert(result);
    assert(stack_is_empty(stack));

    stack_destroy(stack);
}

static void test_sort_single(sorting_t sort)
{
    house_t house = create_house(2020);
    stack_t *stack = stack_from_array(&house, 1);

    assert(stack != NULL);

    bool result = sort(stack, house_compare);

    assert(result);
    assert(stack_size(stack) == 1);
    assert(house_compare(stack_top(stack), &house) == 0);

    stack_destroy(stack);
}

static void test_sort_duplicates(sorting_t sort)
{
    house_t array[] = {
        create_house(2020),
        create_house(1980),
        create_house(2020),
        create_house(1980),
        create_house(2000)
    };

    int expected[] = {1980, 1980, 2000, 2020, 2020};

    stack_t *stack = stack_from_array(array, 5);

    assert(stack != NULL);

    bool result = sort(stack, house_compare);

    assert(result);
    assert(stack_size(stack) == 5);

    for (size_t i = 0; i < 5; i++)
        assert(stack_get(stack, i)->year == expected[i]);

    stack_destroy(stack);
}

static void test_sort_sorted(sorting_t sort)
{
    house_t array[] = {
        create_house(1950),
        create_house(1980),
        create_house(2000),
        create_house(2020)
    };

    stack_t *stack = stack_from_array(array, 4);

    assert(stack != NULL);

    bool result = sort(stack, house_compare);

    assert(result);
    assert(stack_size(stack) == 4);

    for (size_t i = 0; i < 4; i++)
        assert(house_compare(stack_get(stack, i), &array[i]) == 0);

    stack_destroy(stack);
}

static void test_sort_reverse(sorting_t sort)
{
    house_t array[] = {
        create_house(2020),
        create_house(2000),
        create_house(1980),
        create_house(1950)
    };

    stack_t *stack = stack_from_array(array, 4);

    assert(stack != NULL);

    bool result = sort(stack, house_compare);

    assert(result);
    assert(stack_size(stack) == 4);

    for (size_t i = 0; i < 4; i++)
        assert(house_compare(stack_get(stack, i), &array[3 - i]) == 0);

    stack_destroy(stack);
}

static void test_sort_all_fields(sorting_t sort)
{
    house_t array[] = {
        create_house(2020),
        create_house(1980),
        create_house(2010),
        create_house(2000)
    };

    strcpy(array[0].developer, "Samolet");
    strcpy(array[1].developer, "PIK");
    strcpy(array[2].developer, "A101");
    strcpy(array[3].developer, "PIK");

    array[0].average_area = 80.5;
    array[1].has_elevator = false;
    array[2].floor_count = 25;
    array[3].apartment_count = 300;

    stack_t *stack = stack_from_array(array, 4);

    assert(stack != NULL);

    bool result = sort(stack, house_compare);

    assert(result);
    assert(stack_size(stack) == 4);
    assert(house_compare(stack_get(stack, 0), &array[2]) == 0);
    assert(house_compare(stack_get(stack, 1), &array[1]) == 0);
    assert(house_compare(stack_get(stack, 2), &array[3]) == 0);
    assert(house_compare(stack_get(stack, 3), &array[0]) == 0);

    stack_destroy(stack);
}

static void test_sort_invalid_arguments(sorting_t sort)
{
    stack_t *stack = stack_create();

    assert(stack != NULL);

    assert(!sort(NULL, house_compare));
    assert(!sort(stack, NULL));
    assert(!sort(NULL, NULL));

    stack_destroy(stack);
}

static void test_sort_equal_years(sorting_t sort)
{
    house_t array[] = {
        create_house(2000),
        create_house(2000),
        create_house(2000)
    };

    array[0].average_area = 75.0;
    array[1].average_area = 45.0;
    array[2].average_area = 60.0;

    stack_t *stack = stack_from_array(array, 3);
    assert(stack != NULL);

    bool result = sort(stack, house_compare);

    assert(result);
    assert(stack_size(stack) == 3);
    assert(house_compare(stack_get(stack, 0), &array[1]) == 0);
    assert(house_compare(stack_get(stack, 1), &array[2]) == 0);
    assert(house_compare(stack_get(stack, 2), &array[0]) == 0);

    stack_destroy(stack);
}

static void test_sort_all_equal(sorting_t sort)
{
    house_t house = create_house(2000);
    house_t array[] = {house, house, house, house};

    stack_t *stack = stack_from_array(array, 4);
    assert(stack != NULL);

    bool result = sort(stack, house_compare);

    assert(result);
    assert(stack_size(stack) == 4);

    for (size_t i = 0; i < 4; i++)
        assert(house_compare(stack_get(stack, i), &house) == 0);

    stack_destroy(stack);
}


static void run_tests(sorting_t sort)
{
    test_sort_ascending(sort);
    test_sort_descending(sort);
    test_sort_empty(sort);
    test_sort_single(sort);
    test_sort_duplicates(sort);
    test_sort_sorted(sort);
    test_sort_reverse(sort);
    test_sort_all_fields(sort);
    test_sort_invalid_arguments(sort);
    test_sort_equal_years(sort);
    test_sort_all_equal(sort);
}

int main()
{
    run_tests(selection_sort);
    printf("All selection sort tests passed.\n");

    run_tests(heap_sort);
    printf("All heap sort tests passed.\n");

    return 0;
}
