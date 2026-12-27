#ifndef CLI_H
#define CLI_H

#include <stdbool.h>
#include <stddef.h>

typedef enum {
    CLI_NONE,
    CLI_GENERATE,
    CLI_SORT,
    CLI_PRINT
} cli_mode_t;

typedef struct {
    cli_mode_t mode;
    size_t count;
    const char *input_file;
    const char *output_file;
    bool descending;
} cli_options_t;

bool cli_parse(int argc, char *argv[], cli_options_t *options);

#endif
