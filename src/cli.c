
#include "cli.h"

#include <string.h>
#include <stdint.h>

static bool parse_count(const char *text, size_t *count)
{
    if (*text == '\0')
        return false;

    size_t value = 0;

    while (*text != '\0') {
        if (*text < '0' || *text > '9')
            return false;

        size_t digit = (size_t)(*text - '0');

        if (value > (SIZE_MAX - digit) / 10)
            return false;

        value = value * 10 + digit;
        text++;
    }

    *count = value;
    return true;
}

static bool set_mode(cli_options_t *options, cli_mode_t mode)
{
    if (options->mode != CLI_NONE)
        return false;

    options->mode = mode;
    return true;
}

static const char *get_value(int argc, char *argv[], int *index)
{
    if (*index + 1 >= argc)
        return NULL;

    (*index)++;

    if (argv[*index][0] == '\0' || argv[*index][0] == '-')
        return NULL;

    return argv[*index];
}

bool cli_parse(int argc, char *argv[], cli_options_t *options)
{
    if (options == NULL || argv == NULL || argc < 2)
        return false;

    *options = (cli_options_t){0};

    bool type_set = false;

    for (int i = 1; i < argc; i++) {
        const char *arg = argv[i];

        if (strcmp(arg, "--generate") == 0 ||
            strcmp(arg, "-g") == 0) {

            if (!set_mode(options, CLI_GENERATE))
                return false;

            const char *value = get_value(argc, argv, &i);

            if (value == NULL ||
                !parse_count(value, &options->count))
                return false;

        } else if (strcmp(arg, "--sort") == 0 ||
                   strcmp(arg, "-s") == 0) {

            if (!set_mode(options, CLI_SORT))
                return false;

        } else if (strcmp(arg, "--print") == 0 ||
                   strcmp(arg, "-P") == 0) {

            if (!set_mode(options, CLI_PRINT))
                return false;

        } else if (strncmp(arg, "--in=", 5) == 0 ||
                   strcmp(arg, "-i") == 0) {

            if (options->input_file != NULL)
                return false;

            const char *value;

            if (strcmp(arg, "-i") == 0)
                value = get_value(argc, argv, &i);
            else
                value = arg + 5;

            if (value == NULL || *value == '\0')
                return false;

            options->input_file = value;

        } else if (strncmp(arg, "--out=", 6) == 0 ||
                   strcmp(arg, "-o") == 0) {

            if (options->output_file != NULL)
                return false;

            const char *value;

            if (strcmp(arg, "-o") == 0)
                value = get_value(argc, argv, &i);
            else
                value = arg + 6;

            if (value == NULL || *value == '\0')
                return false;

            options->output_file = value;

        } else if (strncmp(arg, "--type=", 7) == 0 ||
                   strcmp(arg, "-t") == 0) {

            if (type_set)
                return false;

            type_set = true;

            if (strcmp(arg, "-t") == 0) {
                const char *value = get_value(argc, argv, &i);

                if (value == NULL)
                    return false;

                if (strcmp(value, "A") == 0)
                    options->descending = false;
                else if (strcmp(value, "D") == 0)
                    options->descending = true;
                else
                    return false;

            } else {
                const char *value = arg + 7;

                if (strcmp(value, "asc") == 0)
                    options->descending = false;
                else if (strcmp(value, "desc") == 0)
                    options->descending = true;
                else
                    return false;
            }

        } else {
            return false;
        }
    }

    if (options->mode == CLI_NONE)
        return false;

    if (options->mode == CLI_GENERATE &&
        options->input_file != NULL)
        return false;

    if (options->mode != CLI_SORT && type_set)
        return false;

    return true;
}
