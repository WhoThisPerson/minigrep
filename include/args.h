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
    int ignore_case;     // Flag to indicate if case should be ignored in matching.
    int count;           // Flag to indicate if only the count of matches should be returned.
    int recursive;       // Flag to indicate if directories should be processed recursively.
    const char *pattern; // The regex pattern to match against.
    char **paths;        // Array of paths (files or directories) to process.
    int path_count;      // Number of paths provided.
} OPTIONS;

/**
 * @brief Structure to hold results of processing files and directories.
 */
typedef struct results {
    size_t match_count;       // Total number of matches found.
    size_t line_count;        // Total number of lines processed.
    size_t file_with_matches; // Total number of files that contained matches.
    int error_occurred;       // Flag to indicate if an error occurred during processing.
} RESULTS;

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