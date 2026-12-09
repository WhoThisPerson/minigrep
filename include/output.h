#ifndef OUTPUT_H
#define OUTPUT_H

#include <stdio.h>
#include <stdlib.h>
#include <regex.h>

/**
 * @brief Prints a matched line with the match highlighted.
 * @param path The path of the file where the match was found.
 * @param line_number The line number of the matched line.
 * @param line The content of the matched line.
 * @param line_length The length of the matched line.
 * @param match The regmatch_t structure containing the match information.
 */
void print_match(const char *path, size_t line_number, const char *line, size_t line_length, const regmatch_t *match);

/**
 * @brief Prints the count of matches found in a file.
 * @param path The path of the file where the matches were found.
 * @param match_count The number of matches found in the file.
 */
void print_count(const char *path, size_t match_count);

#endif