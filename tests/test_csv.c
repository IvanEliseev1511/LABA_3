
#include "csv.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static house_t create_house()
{
    house_t house = {
        .developer = "PIK",
        .district = "Arbat",
        .type = HOUSE_PANEL,
        .year = 2020,
        .has_elevator = true,
        .has_garbage_chute = false,
        .apartment_count = 120,
        .floor_count = 16,
        .average_area = 55.50
    };

    return house;
}

static void test_csv_write_house()
{
    house_t house = create_house();
    FILE *file = tmpfile();

    assert(file != NULL);

    bool result = csv_write_house(file, &house);

    assert(result);

    rewind(file);

    char line[256];

    assert(fgets(line, sizeof(line), file) != NULL);

    assert(strcmp(line,
           "PIK,Arbat,Panel,2020,1,0,120,16,55.5\n") == 0);

    fclose(file);
}

static void test_csv_read_house()
{
    FILE *file = tmpfile();

    assert(file != NULL);

    fputs("PIK,Arbat,Panel,2020,1,0,120,16,55.50\n", file);

    rewind(file);

    house_t expected = create_house();
    house_t actual;

    bool result = csv_read_house(file, &actual);

    assert(result);
    assert(house_compare(&expected, &actual) == 0);

    fclose(file);
}

static void test_csv_round_trip()
{
    house_t expected = create_house();

    expected.type = HOUSE_MONOLITHIC;
    expected.average_area = 63.123456789;

    FILE *file = tmpfile();

    assert(file != NULL);

    bool written = csv_write_house(file, &expected);

    assert(written);

    rewind(file);

    house_t actual;

    bool read = csv_read_house(file, &actual);

    assert(read);
    assert(house_compare(&expected, &actual) == 0);

    fclose(file);
}

static void test_csv_quoted_fields()
{
    house_t expected = create_house();

    strcpy(expected.developer, "Company, Group");
    strcpy(expected.district, "District \"A\"");

    FILE *file = tmpfile();

    assert(file != NULL);

    bool written = csv_write_house(file, &expected);

    assert(written);

    rewind(file);

    house_t actual;

    bool read = csv_read_house(file, &actual);

    assert(read);
    assert(house_compare(&expected, &actual) == 0);

    fclose(file);
}

static void test_csv_invalid_data()
{
    const char *cases[] = {
        "",
        "PIK,Arbat,Panel",
        "PIK,Arbat,Unknown,2020,1,0,120,16,55.5",
        "PIK,Arbat,Panel,abc,1,0,120,16,55.5",
        "PIK,Arbat,Panel,99,1,0,120,16,55.5",
        "PIK,Arbat,Panel,2020,2,0,120,16,55.5",
        "PIK,Arbat,Panel,2020,1,X,120,16,55.5",
        "PIK,Arbat,Panel,2020,1,0,-1,16,55.5",
        "PIK,Arbat,Panel,2020,1,0,120,0,55.5",
        "PIK,Arbat,Panel,2020,1,0,120,16,-55.5",
        "PIK,Arbat,Panel,2020,1,0,120,16,abc",
        "PIK,Arbat,Panel,2020,1,0,120,16,nan",
        "PIK,Arbat,Panel,2020,1,0,120,16,inf",
        "PIK,Arbat,Panel,2020,1,0,120,16,55.5,extra",
        ",Arbat,Panel,2020,1,0,120,16,55.5",
        "PIK,,Panel,2020,1,0,120,16,55.5",
        "\"PIK,Arbat,Panel,2020,1,0,120,16,55.5",
        "PIK,Arbat,Panel,999999999999999999999,1,0,120,16,55.5"
    };

    size_t count = sizeof(cases) / sizeof(cases[0]);

    for (size_t i = 0; i < count; i++) {
        FILE *file = tmpfile();

        assert(file != NULL);

        fputs(cases[i], file);

        rewind(file);

        house_t house;

        bool result = csv_read_house(file, &house);

        assert(!result);

        fclose(file);
    }
}

static void test_csv_stack()
{
    house_t first = create_house();
    house_t second = create_house();
    house_t third = create_house();

    second.year = 2010;
    second.type = HOUSE_BRICK;
    third.year = 2000;

    house_t houses[] = {first, second, third};

    stack_t *original = stack_from_array(houses, 3);

    assert(original != NULL);

    FILE *file = tmpfile();

    assert(file != NULL);

    bool written = csv_write_stack(file, original);

    assert(written);
    assert(stack_size(original) == 3);

    rewind(file);

    stack_t *restored = csv_read_stack(file);

    assert(restored != NULL);
    assert(stack_size(restored) == 3);

    for (size_t i = 0; i < 3; i++) {
        house_t actual;

        bool result = stack_pop(restored, &actual);

        assert(result);
        assert(house_compare(&houses[i], &actual) == 0);
    }

    stack_destroy(original);
    stack_destroy(restored);

    fclose(file);
}

static void test_csv_empty_stack()
{
    stack_t *original = stack_create();

    assert(original != NULL);

    FILE *file = tmpfile();

    assert(file != NULL);

    bool written = csv_write_stack(file, original);

    assert(written);

    rewind(file);

    stack_t *restored = csv_read_stack(file);

    assert(restored != NULL);
    assert(stack_is_empty(restored));

    stack_destroy(original);
    stack_destroy(restored);

    fclose(file);
}

static void test_csv_invalid_stack()
{
    FILE *file = tmpfile();

    assert(file != NULL);

    fputs("PIK,Arbat,Panel,2020,1,0,120,16,55.5\n", file);
    fputs("invalid data\n", file);

    rewind(file);

    stack_t *stack = csv_read_stack(file);

    assert(stack == NULL);

    fclose(file);
}

static void test_csv_null_arguments()
{
    FILE *file = tmpfile();

    assert(file != NULL);

    house_t house = create_house();

    assert(!csv_write_house(NULL, &house));
    assert(!csv_write_house(file, NULL));
    assert(!csv_read_house(NULL, &house));
    assert(!csv_read_house(file, NULL));
    assert(!csv_write_stack(file, NULL));
    assert(!csv_write_stack(NULL, NULL));
    assert(csv_read_stack(NULL) == NULL);

    fclose(file);
}

int main() {
    test_csv_write_house();
    test_csv_read_house();
    test_csv_round_trip();
    test_csv_quoted_fields();
    test_csv_invalid_data();
    test_csv_stack();
    test_csv_empty_stack();
    test_csv_invalid_stack();
    test_csv_null_arguments();

    printf("All CSV tests passed.\n");

    return 0;
}
