#ifndef MATCHER_H
#define MATCHER_H

#include <regex.h>

/**
 * Verifies that a valid regular expression was entered and compiles it.
 * @param regex Pointer to the regex_t structure to populate.
 * @param pattern The regex pattern to compile.
 * @param ignore_case Whether to ignore case when matching.
 * @return 0 on success, -1 on failure.
 */
int compile_regex(regex_t *regex, const char *pattern, int ignore_case);

/**
 * Matches a line against a compiled regular expression.
 * @param regex Pointer to the compiled regex_t structure.
 * @param line The line to match against the regex.
 * @param match Pointer to a regmatch_t structure to store match information.
 * @return 1 if the line matches the regex, 0 if it does not match, and -1 on error.
 */
int match_line(regex_t *regex, const char *line, regmatch_t *match);

/**
 * Frees the resources associated with a compiled regular expression.
 * @param regex Pointer to the compiled regex_t structure to free.
 */
void free_regex(regex_t *regex);

#endif
