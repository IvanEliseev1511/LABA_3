#ifndef CSV_H
#define CSV_H

#include <stdio.h>
#include "house.h"
#include "stack.h"

bool csv_write_house(FILE *file, const house_t *house);
bool csv_read_house(FILE *file, house_t *house);
bool csv_write_stack(FILE *file, stack_t *stack);
stack_t *csv_read_stack(FILE *file);

#endif
