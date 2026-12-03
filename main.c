#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

#include "debug.h"

#define TRUE 1
#define FALSE 0


/**
 * @brief Define the long options for command-line arguments.
 */
static struct option long_options[] = {
    /* name          has_arg            flag   val*/
    {"ignore-case",  no_argument,       NULL,  'i'},
    {"count",        no_argument,       NULL,  'c'},
    {NULL,           0,                 NULL,  0}
};

/** 
 * @brief Structure to hold command-line options. 
*/
typedef struct options {
    int ignore_case;
    int count;
    const char *pattern;
    char **paths;
    int path_count;
} OPTIONS;

/**
 * @brief Process command-line arguments and populate the options structure.
 * 
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @param opts Pointer to the options structure to populate.
 */
void process_args(int argc, char** argv, OPTIONS* opts) {
    int opt;
    int option_index = 0;

    while ((opt = getopt_long(argc, argv, "ic", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'i':
                opts->ignore_case = TRUE;
                break;
            case 'c':
                opts->count = TRUE;
                break;
            default:
                fprintf(stderr, "Usage: %s [options] PATTERN [FILE...]\n", argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    // First non-option argument is the pattern
    if (optind >= argc) {
        fprintf(stderr, "Usage: %s [options] PATTERN [FILE...]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    opts->pattern = argv[optind];
    optind++;

    // Remaining args are paths
    opts->path_count = argc - optind;
    opts->paths = &argv[optind];
}


int main(int argc, char** argv) {

    OPTIONS opts = {0};

    process_args(argc, argv, &opts);

    debug("Ignore case: %d", opts.ignore_case);
    debug("Count: %d", opts.count);
    debug("Pattern: %s", opts.pattern);
    debug("Number of paths: %d", opts.path_count);
    debug("Paths:");
    for (int i = 0; i < opts.path_count; i++) {
        debug(" * %s", opts.paths[i]);
    }

    return EXIT_SUCCESS;
}