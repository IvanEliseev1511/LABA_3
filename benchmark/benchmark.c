#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>

#include "generation.h"
#include "sortings.h"

#define REPEATS 20
#define BATCH_SIZE 5

typedef bool (*sorting_t)(stack_t *, comparator_t);

static double measure_sort(sorting_t sort, stack_t *source)
{
    stack_t *copies[BATCH_SIZE] = {0};
    size_t size = stack_size(source);
    house_t *array = stack_to_array(source);

    if (size > 0 && array == NULL)
        return -1.0;

    for (size_t i = 0; i < BATCH_SIZE; i++) {
        copies[i] = stack_from_array(array, size);

        if (copies[i] == NULL) {
            for (size_t j = 0; j < i; j++)
                stack_destroy(copies[j]);

            free(array);
            return -1.0;
        }
    }

    free(array);

    LARGE_INTEGER frequency;
    LARGE_INTEGER start;
    LARGE_INTEGER end;

    bool success = QueryPerformanceFrequency(&frequency) != 0;

    if (success)
        success = QueryPerformanceCounter(&start) != 0;

    if (success) {
        for (size_t i = 0; i < BATCH_SIZE; i++) {
            if (!sort(copies[i], house_compare)) {
                success = false;
                break;
            }
        }

        if (!QueryPerformanceCounter(&end))
            success = false;
    }

    for (size_t i = 0; i < BATCH_SIZE; i++)
        stack_destroy(copies[i]);

    if (!success)
        return -1.0;

    return (double)(end.QuadPart - start.QuadPart)
        / (double)frequency.QuadPart
        / BATCH_SIZE;
}

static bool measure_pair(FILE *file, stack_t *source,
                         const char *mode, size_t repeat)
{
    double selection_time;
    double heap_time;

    if (repeat % 2 == 0) {
        selection_time = measure_sort(selection_sort, source);
        heap_time = measure_sort(heap_sort, source);
    } else {
        heap_time = measure_sort(heap_sort, source);
        selection_time = measure_sort(selection_sort, source);
    }

    if (selection_time < 0.0 || heap_time < 0.0)
        return false;

    size_t size = stack_size(source);

    if (fprintf(file, "selection,%s,%zu,%zu,%d,%.12f\n",
                mode, size, repeat, BATCH_SIZE,
                selection_time) < 0)
        return false;

    if (fprintf(file, "heap,%s,%zu,%zu,%d,%.12f\n",
                mode, size, repeat, BATCH_SIZE,
                heap_time) < 0)
        return false;

    return true;
}

static bool measure_fixed_data(FILE *file, size_t size)
{
    stack_t *source = generate_houses(size);

    if (source == NULL)
        return false;

    bool success = true;

    for (size_t i = 0; i < REPEATS; i++) {
        if (!measure_pair(file, source, "fixed", i + 1)) {
            success = false;
            break;
        }
    }

    stack_destroy(source);

    return success;
}

static bool measure_random_data(FILE *file, size_t size)
{
    for (size_t i = 0; i < REPEATS; i++) {
        stack_t *source = generate_houses(size);

        if (source == NULL)
            return false;

        bool success = measure_pair(file, source,
                                    "random", i + 1);

        stack_destroy(source);

        if (!success)
            return false;
    }

    return true;
}

int main()
{
    const size_t sizes[] = {
        10, 20, 50, 100, 150,
        200, 300, 400, 500, 750, 1000
    };

    size_t count = sizeof(sizes) / sizeof(sizes[0]);

    srand(42);

    FILE *file = fopen("benchmark/results.csv", "w");

    if (file == NULL) {
        fprintf(stderr, "Failed to open results file.\n");
        return EXIT_FAILURE;
    }

    if (fprintf(file,
        "algorithm,mode,size,repeat,batch_size,time_seconds\n") < 0) {
        fclose(file);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < count; i++) {
        printf("Measuring N = %zu...\n", sizes[i]);
        fflush(stdout);

        if (!measure_fixed_data(file, sizes[i]) ||
            !measure_random_data(file, sizes[i])) {
            fprintf(stderr, "Measurement failed.\n");
            fclose(file);
            return EXIT_FAILURE;
        }

        if (fflush(file) == EOF) {
            fclose(file);
            return EXIT_FAILURE;
        }

        printf("N = %zu completed.\n", sizes[i]);
    }

    if (fclose(file) == EOF)
        return EXIT_FAILURE;

    printf("Benchmark completed.\n");
    printf("Results saved to benchmark/results.csv\n");

    return EXIT_SUCCESS;
}
