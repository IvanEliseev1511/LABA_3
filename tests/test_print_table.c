#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "print_table.h"

static house_t create_house(void)
{
    house_t house = {
        "PIK",
        "Arbat",
        HOUSE_PANEL,
        2020,
        true,
        false,
        120,
        16,
        55.5
    };

    return house;
}

static void test_print_single_house(void)
{
    stack_t *stack = stack_create();
    FILE *file = tmpfile();
    house_t house = create_house();
    char buffer[2048] = {0};

    assert(stack != NULL);
    assert(file != NULL);
    assert(stack_push(stack, &house));

    bool result = print_table(file, stack);

    rewind(file);
    fread(buffer, 1, sizeof(buffer) - 1, file);

    assert(result);
    assert(strstr(buffer, "Developer") != NULL);
    assert(strstr(buffer, "District") != NULL);
    assert(strstr(buffer, "PIK") != NULL);
    assert(strstr(buffer, "Arbat") != NULL);
    assert(strstr(buffer, "Panel") != NULL);
    assert(strstr(buffer, "2020") != NULL);
    assert(strstr(buffer, "YES") != NULL);
    assert(strstr(buffer, "NO") != NULL);
    assert(strstr(buffer, "120") != NULL);
    assert(strstr(buffer, "16") != NULL);
    assert(strstr(buffer, "55.50") != NULL);

    fclose(file);
    stack_destroy(stack);
}

static void test_print_empty_stack(void)
{
    stack_t *stack = stack_create();
    FILE *file = tmpfile();
    char buffer[2048] = {0};

    assert(stack != NULL);
    assert(file != NULL);

    bool result = print_table(file, stack);

    rewind(file);
    fread(buffer, 1, sizeof(buffer) - 1, file);

    assert(result);
    assert(strstr(buffer, "Developer") != NULL);
    assert(strstr(buffer, "Average area") != NULL);

    size_t lines = 0;

    for (size_t i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] == '\n')
            lines++;
    }

    assert(lines == 2);

    fclose(file);
    stack_destroy(stack);
}

static void test_print_preserves_stack(void)
{
    stack_t *stack = stack_create();
    FILE *file = tmpfile();

    house_t first = create_house();
    house_t second = create_house();

    strcpy(second.developer, "Samolet");

    assert(stack != NULL);
    assert(file != NULL);
    assert(stack_push(stack, &first));
    assert(stack_push(stack, &second));

    bool result = print_table(file, stack);

    assert(result);
    assert(stack_size(stack) == 2);
    assert(house_compare(stack_get(stack, 0), &second) == 0);
    assert(house_compare(stack_get(stack, 1), &first) == 0);

    fclose(file);
    stack_destroy(stack);
}

static void test_print_order(void)
{
    stack_t *stack = stack_create();
    FILE *file = tmpfile();
    char buffer[2048] = {0};

    house_t first = create_house();
    house_t second = create_house();

    strcpy(second.developer, "Samolet");

    assert(stack != NULL);
    assert(file != NULL);
    assert(stack_push(stack, &first));
    assert(stack_push(stack, &second));

    bool result = print_table(file, stack);

    rewind(file);
    fread(buffer, 1, sizeof(buffer) - 1, file);

    const char *first_position = strstr(buffer, "PIK");
    const char *second_position = strstr(buffer, "Samolet");

    assert(result);
    assert(first_position != NULL);
    assert(second_position != NULL);
    assert(second_position < first_position);

    fclose(file);
    stack_destroy(stack);
}

static void test_print_column_width(void)
{
    stack_t *stack = stack_create();
    FILE *file = tmpfile();
    house_t house = create_house();

    char header[512];
    char separator[512];
    char row[512];

    assert(stack != NULL);
    assert(file != NULL);
    assert(stack_push(stack, &house));

    bool result = print_table(file, stack);

    rewind(file);

    assert(result);
    assert(fgets(header, sizeof(header), file) != NULL);
    assert(fgets(separator, sizeof(separator), file) != NULL);
    assert(fgets(row, sizeof(row), file) != NULL);

    assert(strlen(header) == strlen(separator));
    assert(strlen(header) == strlen(row));

    fclose(file);
    stack_destroy(stack);
}

static void test_print_invalid_arguments(void)
{
    stack_t *stack = stack_create();
    FILE *file = tmpfile();

    assert(stack != NULL);
    assert(file != NULL);

    assert(!print_table(NULL, stack));
    assert(!print_table(file, NULL));
    assert(!print_table(NULL, NULL));

    fclose(file);
    stack_destroy(stack);
}

int main()
{
    test_print_single_house();
    test_print_empty_stack();
    test_print_preserves_stack();
    test_print_order();
    test_print_column_width();
    test_print_invalid_arguments();

    printf("All print table tests passed.\n");

    return 0;
}
