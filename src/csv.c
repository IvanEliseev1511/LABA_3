
#include "csv.h"

#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

#define CSV_LINE_LENGTH 2048
#define CSV_FIELD_COUNT 9

static bool write_text(FILE *file, const char *text)
{
    if (strpbrk(text, "\r\n") != NULL)
        return false;

    if (strpbrk(text, ",\"") == NULL)
        return fputs(text, file) != EOF;

    if (fputc('"', file) == EOF)
        return false;

    while (*text != '\0') {
        if (*text == '"' && fputc('"', file) == EOF)
            return false;

        if (fputc(*text, file) == EOF)
            return false;

        text++;
    }

    return fputc('"', file) != EOF;
}

static bool split_fields(char *line, char *fields[])
{
    char *read = line;
    char *write = line;

    for (size_t i = 0; i < CSV_FIELD_COUNT; i++) {
        fields[i] = write;

        if (*read == '"') {
            read++;

            while (true) {
                if (*read == '\0')
                    return false;

                if (*read == '"') {
                    read++;

                    if (*read == '"') {
                        *write++ = *read++;
                    } else {
                        break;
                    }
                } else {
                    *write++ = *read++;
                }
            }
        } else {
            while (*read != ',' && *read != '\0') {
                if (*read == '"')
                    return false;

                *write++ = *read++;
            }
        }

        char separator = *read;

        if (i < CSV_FIELD_COUNT - 1) {
            if (separator != ',')
                return false;

            read++;
        } else if (separator != '\0') {
            return false;
        }

        *write++ = '\0';
    }

    return true;
}

static bool parse_int(const char *text, int *value)
{
    char *end;

    errno = 0;
    long number = strtol(text, &end, 10);

    if (end == text || *end != '\0' ||
        errno == ERANGE ||
        number < INT_MIN || number > INT_MAX)
        return false;

    *value = (int)number;

    return true;
}

static bool parse_double(const char *text, double *value)
{
    char *end;

    errno = 0;
    double number = strtod(text, &end);

    if (end == text || *end != '\0' ||
        errno == ERANGE || !isfinite(number))
        return false;

    *value = number;

    return true;
}

static bool parse_bool(const char *text, bool *value)
{
    if (strcmp(text, "1") == 0) {
        *value = true;
        return true;
    }

    if (strcmp(text, "0") == 0) {
        *value = false;
        return true;
    }

    return false;
}

static bool parse_type(const char *text, house_type_t *type)
{
    if (strcmp(text, "Panel") == 0)
        *type = HOUSE_PANEL;
    else if (strcmp(text, "Brick") == 0)
        *type = HOUSE_BRICK;
    else if (strcmp(text, "Monolithic") == 0)
        *type = HOUSE_MONOLITHIC;
    else
        return false;

    return true;
}

bool csv_write_house(FILE *file, const house_t *house)
{
    if (file == NULL || house == NULL)
        return false;

    if (!write_text(file, house->developer))
        return false;

    if (fputc(',', file) == EOF)
        return false;

    if (!write_text(file, house->district))
        return false;

    return fprintf(file, ",%s,%d,%d,%d,%d,%d,%.17g\n",
                   house_type_to_string(house->type),
                   house->year,
                   house->has_elevator,
                   house->has_garbage_chute,
                   house->apartment_count,
                   house->floor_count,
                   house->average_area) >= 0;
}

bool csv_read_house(FILE *file, house_t *house)
{
    if (file == NULL || house == NULL)
        return false;

    char line[CSV_LINE_LENGTH];

    if (fgets(line, sizeof(line), file) == NULL)
        return false;

    size_t length = strlen(line);

    if (length == sizeof(line) - 1 &&
        line[length - 1] != '\n')
        return false;

    while (length > 0 &&
           (line[length - 1] == '\n' ||
            line[length - 1] == '\r')) {
        line[--length] = '\0';
    }

    char *fields[CSV_FIELD_COUNT];

    if (!split_fields(line, fields))
        return false;

    house_t result = {0};

    if (strlen(fields[0]) == 0 ||
        strlen(fields[0]) >= HOUSE_NAME_LENGTH ||
        strlen(fields[1]) == 0 ||
        strlen(fields[1]) >= HOUSE_NAME_LENGTH)
        return false;

    strcpy(result.developer, fields[0]);
    strcpy(result.district, fields[1]);

    if (!parse_type(fields[2], &result.type) ||
        !parse_int(fields[3], &result.year) ||
        !parse_bool(fields[4], &result.has_elevator) ||
        !parse_bool(fields[5], &result.has_garbage_chute) ||
        !parse_int(fields[6], &result.apartment_count) ||
        !parse_int(fields[7], &result.floor_count) ||
        !parse_double(fields[8], &result.average_area))
        return false;

    if (result.year < 1000 || result.year > 9999 ||
        result.apartment_count <= 0 ||
        result.floor_count <= 0 ||
        result.average_area <= 0)
        return false;

    *house = result;

    return true;
}

bool csv_write_stack(FILE *file, stack_t *stack)
{
    if (file == NULL || stack == NULL)
        return false;

    size_t size = stack_size(stack);

    if (size == 0)
        return true;

    house_t *array = stack_to_array(stack);

    if (array == NULL)
        return false;

    bool result = true;

    for (size_t i = 0; i < size; i++) {
        if (!csv_write_house(file, &array[i])) {
            result = false;
            break;
        }
    }

    free(array);

    return result;
}

stack_t *csv_read_stack(FILE *file)
{
    if (file == NULL)
        return NULL;

    stack_t *temp = stack_create();

    if (temp == NULL)
        return NULL;

    int ch;

    while ((ch = fgetc(file)) != EOF) {
        house_t house;

        if (ungetc(ch, file) == EOF ||
            !csv_read_house(file, &house) ||
            !stack_push(temp, &house)) {
            stack_destroy(temp);
            return NULL;
        }
    }

    if (ferror(file)) {
        stack_destroy(temp);
        return NULL;
    }

    stack_t *stack = stack_create();

    if (stack == NULL) {
        stack_destroy(temp);
        return NULL;
    }

    while (!stack_is_empty(temp)) {
        house_t house;

        stack_pop(temp, &house);

        if (!stack_push(stack, &house)) {
            stack_destroy(temp);
            stack_destroy(stack);
            return NULL;
        }
    }

    stack_destroy(temp);

    return stack;
}
