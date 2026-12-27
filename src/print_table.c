#include "print_table.h"
#include <stdlib.h>

static bool print_header(FILE *file)
{
    return fprintf(file,
        "%-20s | %-20s | %-12s | %4s | %-8s | %-13s | %10s | %6s | %12s\n",
        "Developer",
        "District",
        "Type",
        "Year",
        "Elevator",
        "Garbage chute",
        "Apartments",
        "Floors",
        "Average area") >= 0;
}

static bool print_separator(FILE *file)
{
    const int widths[] = {20, 20, 12, 4, 8, 13, 10, 6, 12};

    for (size_t i = 0; i < sizeof(widths) / sizeof(widths[0]); i++) {
        for (int j = 0; j < widths[i]; j++) {
            if (fputc('-', file) == EOF)
                return false;
        }

        if (i + 1 < sizeof(widths) / sizeof(widths[0])) {
            if (fputs("-+-", file) == EOF)
                return false;
        }
    }

    return fputc('\n', file) != EOF;
}

static bool print_house(FILE *file, const house_t *house)
{
    return fprintf(file,
        "%-20.20s | %-20.20s | %-12s | %4d | %-8s | %-13s | %10d | %6d | %12.2f\n",
        house->developer,
        house->district,
        house_type_to_string(house->type),
        house->year,
        house->has_elevator ? "YES" : "NO",
        house->has_garbage_chute ? "YES" : "NO",
        house->apartment_count,
        house->floor_count,
        house->average_area) >= 0;
}

bool print_table(FILE *file, stack_t *stack)
{
    if (file == NULL || stack == NULL)
        return false;

    size_t size = stack_size(stack);
    house_t *array = NULL;

    if (size > 0) {
        array = stack_to_array(stack);

        if (array == NULL)
            return false;
    }

    bool result = print_header(file) && print_separator(file);

    for (size_t i = 0; i < size && result; i++)
        result = print_house(file, &array[i]);

    free(array);

    return result;
}
