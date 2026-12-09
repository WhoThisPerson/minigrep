#ifndef FILE_H
#define FILE_H

#include <regex.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>

#include "args.h"

/**
 * Processes a given path, which can be either a file or a directory.
 * @param path The path to process.
 * @param opts Pointer to the options structure.
 * @param regex Pointer to the compiled regex_t structure for matching.
 * @return RESULTS structure containing the results of processing the path.
 */
RESULTS process_path(const char *path, const OPTIONS *opts, regex_t *regex);

/**
 * Processes a file at the given path, reading it line by line and matching each line against the provided regex.
 * @param path The path to the file to process.
 * @param opts Pointer to the options structure.
 * @param regex Pointer to the compiled regex_t structure for matching.
 * @return RESULTS structure containing the results of processing the file.
 */
RESULTS process_file(const char *path, const OPTIONS *opts, regex_t *regex);

/**
 * Processes a directory at the given path, recursively processing all files within it and matching their contents against the provided regex.
 * @param path The path to the directory to process.
 * @param opts Pointer to the options structure.
 * @param regex Pointer to the compiled regex_t structure for matching.
 * @return RESULTS structure containing the results of processing the directory.
 */
RESULTS process_directory(const char *path, const OPTIONS *opts, regex_t *regex);

#endif