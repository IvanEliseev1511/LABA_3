#include "generation.h"

#include <stdlib.h>
#include <string.h>

static const char *developers[] = {
    "PIK",
    "Samolet",
    "Etalon",
    "A101",
    "Donstroy",
    "MR Group",
    "Level Group",
    "LSR",
    "Ingrad",
    "Sminex",
    "Glorax",
    "Capital Group"
};

static const char *districts[] = {
    "Arbat",
    "Sokol",
    "Mitino",
    "Butovo",
    "Maryino",
    "Kuntsevo",
    "Chertanovo",
    "Izmailovo",
    "Otradnoe",
    "Khamovniki",
    "Ramenki",
    "Kurkino"
};

static const house_type_t types[] = {
    HOUSE_PANEL,
    HOUSE_BRICK,
    HOUSE_MONOLITHIC
};

static const int years[] = {
    1950, 1960, 1970, 1980, 1990,
    2000, 2005, 2010, 2015, 2020,
    2021, 2022, 2023, 2024, 2025, 2026
};

static const bool flags[] = {
    false, true
};

static const int apartment_counts[] = {
    20, 40, 60, 80, 100, 120,
    150, 200, 250, 300, 400, 500
};

static const int floor_counts[] = {
    3, 5, 9, 12, 14, 16, 17,
    20, 22, 25, 30, 35
};

static const double areas[] = {
    25.50, 30.25, 35.80, 40.50,
    45.75, 50.20, 55.50, 60.80,
    65.25, 70.50, 80.75, 90.20,
    100.50, 120.80
};

#define BANK_SIZE(bank) (sizeof(bank) / sizeof((bank)[0]))

static size_t random_index(size_t size)
{
    return (size_t)rand() % size;
}

house_t generate_house(void)
{
    house_t house = {0};

    strcpy(house.developer,
           developers[random_index(BANK_SIZE(developers))]);

    strcpy(house.district,
           districts[random_index(BANK_SIZE(districts))]);

    house.type = types[random_index(BANK_SIZE(types))];

    house.year = years[random_index(BANK_SIZE(years))];

    house.has_elevator =
        flags[random_index(BANK_SIZE(flags))];

    house.has_garbage_chute =
        flags[random_index(BANK_SIZE(flags))];

    house.apartment_count =
        apartment_counts[random_index(BANK_SIZE(apartment_counts))];

    house.floor_count =
        floor_counts[random_index(BANK_SIZE(floor_counts))];

    house.average_area =
        areas[random_index(BANK_SIZE(areas))];

    return house;
}

stack_t *generate_houses(size_t count)
{
    stack_t *stack = stack_create();

    if (stack == NULL)
        return NULL;

    for (size_t i = 0; i < count; i++) {
        house_t house = generate_house();

        if (!stack_push(stack, &house)) {
            stack_destroy(stack);
            return NULL;
        }
    }

    return stack;
}
