#ifndef ARGS_H
#define ARGS_H

#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

#define TRUE 1
#define FALSE 0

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
 * @brief Define the long options for command-line arguments.
 */
extern const struct option long_options[];

/**
 * @brief Process command-line arguments and populate the options structure.
 * 
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments.
 * @param opts Pointer to the options structure to populate.
 * @return 0 on success, non-zero on failure.
 */
int process_args(int argc, char **argv, OPTIONS *opts);

#endif