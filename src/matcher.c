#include <stdio.h>

#include "matcher.h"


int compile_regex(regex_t *regex, const char *pattern, int ignore_case) {

    int flags = REG_EXTENDED;

    if (ignore_case) flags |= REG_ICASE;

    int result = regcomp(regex, pattern, flags);

    if (result != 0) {
        char error_buffer[256];

        regerror(result, regex, error_buffer, sizeof(error_buffer));
        fprintf(stderr, "Regex compilation error: %s\n", error_buffer);

        return -1;
    }

    return 0;
}

int match_line(regex_t *regex, const char *line, regmatch_t *match) {
    return regexec(regex, line, 1, match, 0) == 0;
}

void free_regex(regex_t *regex) {
    regfree(regex);
}