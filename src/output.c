#include "output.h"

void print_match(const char *path, size_t line_number, const char *line, size_t line_length, const regmatch_t *match) {

    printf("%s: %zu: ", path, line_number);

    fwrite(line, 1, match->rm_so, stdout);

    printf("\033[1;31m");
    fwrite(line + match->rm_so, 1, match->rm_eo - match->rm_so, stdout);
    printf("\033[0m");

    fwrite(line + match->rm_eo, 1, line_length - match->rm_eo, stdout);

    if (line_length == 0 || line[line_length - 1] != '\n') {
        putchar('\n');
    }
}

void print_count(const char *path, size_t match_count) {
    printf("%s: %zu matching lines\n", path, match_count);
}