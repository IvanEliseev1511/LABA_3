#include "cli.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_generate_long()
{
    char *argv[] = {
        "lab3", "--generate", "100", "--out=data.csv"
    };

    cli_options_t options;

    bool result = cli_parse(4, argv, &options);

    assert(result);
    assert(options.mode == CLI_GENERATE);
    assert(options.count == 100);
    assert(options.input_file == NULL);
    assert(strcmp(options.output_file, "data.csv") == 0);
}

static void test_generate_short()
{
    char *argv[] = {
        "lab3", "-g", "50", "-o", "data.csv"
    };

    cli_options_t options;

    bool result = cli_parse(5, argv, &options);

    assert(result);
    assert(options.mode == CLI_GENERATE);
    assert(options.count == 50);
    assert(strcmp(options.output_file, "data.csv") == 0);
}

static void test_sort_long()
{
    char *argv[] = {
        "lab3", "--sort", "--in=data.csv",
        "--out=sorted.csv", "--type=desc"
    };

    cli_options_t options;

    bool result = cli_parse(5, argv, &options);

    assert(result);
    assert(options.mode == CLI_SORT);
    assert(strcmp(options.input_file, "data.csv") == 0);
    assert(strcmp(options.output_file, "sorted.csv") == 0);
    assert(options.descending);
}

static void test_sort_short()
{
    char *argv[] = {
        "lab3", "-s", "-i", "data.csv",
        "-o", "sorted.csv", "-t", "A"
    };

    cli_options_t options;

    bool result = cli_parse(8, argv, &options);

    assert(result);
    assert(options.mode == CLI_SORT);
    assert(strcmp(options.input_file, "data.csv") == 0);
    assert(strcmp(options.output_file, "sorted.csv") == 0);
    assert(!options.descending);
}

static void test_sort_direction()
{
    char *ascending[] = {
        "lab3", "--sort", "--type=asc"
    };

    char *descending[] = {
        "lab3", "-s", "-t", "D"
    };

    cli_options_t options;

    bool first = cli_parse(3, ascending, &options);

    assert(first);
    assert(!options.descending);

    bool second = cli_parse(4, descending, &options);

    assert(second);
    assert(options.descending);
}

static void test_print_long()
{
    char *argv[] = {
        "lab3", "--print", "--in=data.csv",
        "--out=table.txt"
    };

    cli_options_t options;

    bool result = cli_parse(4, argv, &options);

    assert(result);
    assert(options.mode == CLI_PRINT);
    assert(strcmp(options.input_file, "data.csv") == 0);
    assert(strcmp(options.output_file, "table.txt") == 0);
}

static void test_print_short()
{
    char *argv[] = {
        "lab3", "-P", "-i", "data.csv",
        "-o", "table.txt"
    };

    cli_options_t options;

    bool result = cli_parse(6, argv, &options);

    assert(result);
    assert(options.mode == CLI_PRINT);
    assert(strcmp(options.input_file, "data.csv") == 0);
    assert(strcmp(options.output_file, "table.txt") == 0);
}

static void test_defaults()
{
    char *generate[] = {"lab3", "-g", "10"};
    char *sort[] = {"lab3", "-s"};
    char *print[] = {"lab3", "-P"};

    cli_options_t options;

    bool first = cli_parse(3, generate, &options);

    assert(first);
    assert(options.output_file == NULL);

    bool second = cli_parse(2, sort, &options);

    assert(second);
    assert(options.input_file == NULL);
    assert(options.output_file == NULL);
    assert(!options.descending);

    bool third = cli_parse(2, print, &options);

    assert(third);
    assert(options.input_file == NULL);
    assert(options.output_file == NULL);
}

static void test_invalid_arguments()
{
    char *cases[][6] = {
        {"lab3"},
        {"lab3", "--unknown"},
        {"lab3", "-g"},
        {"lab3", "-g", "-10"},
        {"lab3", "-g", "abc"},
        {"lab3", "-g", "12.5"},
        {"lab3", "-g", ""},
        {"lab3", "-g", "999999999999999999999999999"},
        {"lab3", "-s", "-P"},
        {"lab3", "-s", "-s"},
        {"lab3", "-s", "-i"},
        {"lab3", "-s", "-o"},
        {"lab3", "-s", "-t"},
        {"lab3", "-s", "--type=wrong"},
        {"lab3", "-s", "-t", "X"},
        {"lab3", "-s", "--in="},
        {"lab3", "-s", "--out="},
        {"lab3", "-s", "-i", "a.csv", "--in=b.csv"},
        {"lab3", "-s", "-o", "a.csv", "--out=b.csv"},
        {"lab3", "-s", "-t", "A", "--type=desc"},
        {"lab3", "-g", "10", "--in=data.csv"},
        {"lab3", "-P", "--type=asc"},
        {"lab3", "--out=data.csv"},
        {"lab3", "-s", "-i", "-o"},
        {"lab3", "-s", "-o", ""},
        {"lab3", "-g", "+10"}
    };

    cli_options_t options;

    size_t size = sizeof(cases) / sizeof(cases[0]);

    for (size_t i = 0; i < size; i++) {
        int argc = 0;

        while (argc < 6 && cases[i][argc] != NULL)
            argc++;

        bool result = cli_parse(argc, cases[i], &options);

        assert(!result);
    }
}

static void test_zero_count()
{
    char *argv[] = {"lab3", "-g", "0"};

    cli_options_t options;

    bool result = cli_parse(3, argv, &options);

    assert(result);
    assert(options.count == 0);
}

static void test_null_arguments()
{
    char *argv[] = {"lab3", "-s"};

    cli_options_t options;

    bool first = cli_parse(2, argv, NULL);
    bool second = cli_parse(2, NULL, &options);

    assert(!first);
    assert(!second);
}

int main() {
    test_generate_long();
    test_generate_short();
    test_sort_long();
    test_sort_short();
    test_sort_direction();
    test_print_long();
    test_print_short();
    test_defaults();
    test_invalid_arguments();
    test_zero_count();
    test_null_arguments();

    printf("All CLI tests passed.\n");

    return 0;
}
