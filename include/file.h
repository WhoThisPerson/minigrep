#ifndef FILE_H
#define FILE_H

#include <regex.h>
#include <sys/stat.h>

/**
 * Processes a given path, which can be either a file or a directory.
 * @param path The path to process.
 * @param regex Pointer to the compiled regex_t structure for matching.
 * @return 0 on success, -1 on failure.
 */
int process_path(const char *path, regex_t *regex);

/**
 * Processes a file at the given path, reading it line by line and matching each line against the provided regex.
 * @param path The path to the file to process.
 * @param regex Pointer to the compiled regex_t structure for matching.
 * @return 0 on success, -1 on failure.
 */
int process_file(const char *path, regex_t *regex);

/**
 * Processes a directory at the given path, recursively processing all files within it and matching their contents against the provided regex.
 * @param path The path to the directory to process.
 * @param regex Pointer to the compiled regex_t structure for matching.
 * @return 0 on success, -1 on failure.
 */
int process_directory(const char *path, regex_t *regex);

#endif