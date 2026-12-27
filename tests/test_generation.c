#include "generation.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void check_house(const house_t *house)
{
    assert(strlen(house->developer) > 0);
    assert(strlen(house->developer) < HOUSE_NAME_LENGTH);

    assert(strlen(house->district) > 0);
    assert(strlen(house->district) < HOUSE_NAME_LENGTH);

    assert(house->type == HOUSE_PANEL ||
           house->type == HOUSE_BRICK ||
           house->type == HOUSE_MONOLITHIC);

    assert(house->year >= 1950);
    assert(house->year <= 2026);

    assert(house->apartment_count >= 20);
    assert(house->apartment_count <= 500);

    assert(house->floor_count >= 3);
    assert(house->floor_count <= 35);

    assert(house->average_area >= 25.50);
    assert(house->average_area <= 120.80);
}

static void test_generate_house()
{
    srand(1);

    house_t house = generate_house();

    check_house(&house);
}

static void test_generate_multiple_houses()
{
    srand(2);

    for (size_t i = 0; i < 1000; i++) {
        house_t house = generate_house();

        check_house(&house);
    }
}

static void test_generate_houses()
{
    srand(3);

    size_t count = 100;

    stack_t *stack = generate_houses(count);

    assert(stack != NULL);
    assert(stack_size(stack) == count);

    while (!stack_is_empty(stack)) {
        house_t house;

        bool result = stack_pop(stack, &house);

        assert(result);
        check_house(&house);
    }

    stack_destroy(stack);
}

static void test_generate_empty_stack()
{
    size_t count = 0;

    stack_t *stack = generate_houses(count);

    assert(stack != NULL);
    assert(stack_is_empty(stack));
    assert(stack_size(stack) == 0);

    stack_destroy(stack);
}

static void test_generation_repeatability()
{
    srand(42);

    house_t first = generate_house();

    srand(42);

    house_t second = generate_house();

    assert(house_compare(&first, &second) == 0);
}

static void test_generation_variability()
{
    srand(5);

    house_t first = generate_house();
    bool different = false;

    for (size_t i = 0; i < 100; i++) {
        house_t current = generate_house();

        if (house_compare(&first, &current) != 0) {
            different = true;
            break;
        }
    }

    assert(different);
}

int main()
{
    test_generate_house();
    test_generate_multiple_houses();
    test_generate_houses();
    test_generate_empty_stack();
    test_generation_repeatability();
    test_generation_variability();

    printf("All generation tests passed.\n");

    return 0;
}
