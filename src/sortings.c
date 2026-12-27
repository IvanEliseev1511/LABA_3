#include "sortings.h"

bool selection_sort(stack_t *stack, comparator_t compare)
{
    if (stack == NULL || compare == NULL)
        return false;

    size_t size = stack_size(stack);

    for (size_t i = 0; i + 1 < size; i++) {
        size_t min_index = i;
        house_t min_house;

        if (!stack_read(stack, i, &min_house))
            return false;

        for (size_t j = i + 1; j < size; j++) {
            house_t current;

            if (!stack_read(stack, j, &current))
                return false;

            if (compare(&current, &min_house) < 0) {
                min_index = j;
                min_house = current;
            }
        }

        if (min_index != i) {
            if (!stack_swap(stack, i, min_index))
                return false;
        }
    }

    return true;
}

static bool sift_down(stack_t *stack, size_t size,
                      size_t root, comparator_t compare)
{
    while (root < size / 2) {
        size_t largest = root;
        size_t left = 2 * root + 1;
        size_t right = left + 1;

        house_t largest_house;
        house_t current;

        if (!stack_read(stack, root, &largest_house))
            return false;

        if (!stack_read(stack, left, &current))
            return false;

        if (compare(&current, &largest_house) > 0) {
            largest = left;
            largest_house = current;
        }

        if (right < size) {
            if (!stack_read(stack, right, &current))
                return false;

            if (compare(&current, &largest_house) > 0) {
                largest = right;
            }
        }

        if (largest == root)
            return true;

        if (!stack_swap(stack, root, largest))
            return false;

        root = largest;
    }

    return true;
}

bool heap_sort(stack_t *stack, comparator_t compare)
{
    if (stack == NULL || compare == NULL)
        return false;

    size_t size = stack_size(stack);

    if (size < 2)
        return true;

    for (size_t i = size / 2; i > 0; i--) {
        if (!sift_down(stack, size, i - 1, compare))
            return false;
    }

    for (size_t i = size; i > 1; i--) {
        if (!stack_swap(stack, 0, i - 1))
            return false;

        if (!sift_down(stack, i - 1, 0, compare))
            return false;
    }

    return true;
}
