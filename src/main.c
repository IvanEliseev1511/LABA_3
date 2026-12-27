#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "cli.h"
#include "generation.h"
#include "csv.h"
#include "print_table.h"
#include "sortings.h"

static int compare_descending(const house_t *a, const house_t *b)
{
    return house_compare(b, a);
}

static stack_t *read_data(const cli_options_t *options)
{
    FILE *input = stdin;
    const char *filename = options->input_file;
    char path[4096];

    if (options->mode == CLI_PRINT && filename == NULL) {
        if (fgets(path, sizeof(path), stdin) == NULL)
            return NULL;

        if (strchr(path, '\n') == NULL && !feof(stdin))
            return NULL;

        path[strcspn(path, "\r\n")] = '\0';

        if (path[0] == '\0')
            return NULL;

        filename = path;
    }

    if (filename != NULL) {
        input = fopen(filename, "r");

        if (input == NULL)
            return NULL;
    }

    stack_t *stack = csv_read_stack(input);

    if (input != stdin)
        fclose(input);

    return stack;
}

static bool write_data(const cli_options_t *options, stack_t *stack)
{
    FILE *output = stdout;

    if (options->output_file != NULL) {
        output = fopen(options->output_file, "w");

        if (output == NULL)
            return false;
    }

    bool result;

    if (options->mode == CLI_PRINT)
        result = print_table(output, stack);
    else
        result = csv_write_stack(output, stack);

    if (output != stdout) {
        if (fclose(output) == EOF)
            result = false;
    } else {
        if (fflush(output) == EOF)
            result = false;
    }

    return result;
}

int main(int argc, char *argv[])
{
    cli_options_t options;

    if (!cli_parse(argc, argv, &options)) {
        fprintf(stderr, "Invalid command line arguments.\n");
        return EXIT_FAILURE;
    }

    stack_t *stack;

    if (options.mode == CLI_GENERATE) {
        srand((unsigned int)time(NULL));
        stack = generate_houses(options.count);
    } else {
        stack = read_data(&options);
    }

    if (stack == NULL) {
        fprintf(stderr, "Failed to prepare data.\n");
        return EXIT_FAILURE;
    }

    if (options.mode == CLI_SORT) {
        comparator_t compare = options.descending
            ? compare_descending
            : house_compare;

        if (!heap_sort(stack, compare)) {
            fprintf(stderr, "Sorting failed.\n");
            stack_destroy(stack);
            return EXIT_FAILURE;
        }
    }

    bool result = write_data(&options, stack);

    stack_destroy(stack);

    if (!result) {
        fprintf(stderr, "Failed to write data.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
