#include "output.h"

void print_match(const char *path, size_t line_number, const char *line, const regmatch_t *match) {
    printf("%s:%zu: ", path, line_number);
    for (size_t i = 0; i < match->rm_so; i++) {
        putchar(line[i]);
    }
    printf("\033[1;31m"); // Start red color
    for (size_t i = match->rm_so; i < match->rm_eo; i++) {
        putchar(line[i]);
    }
    printf("\033[0m"); // Reset color
    for (size_t i = match->rm_eo; line[i] != '\0'; i++) {
        putchar(line[i]);
    }
}

void print_count(const char *path, size_t match_count) {
    printf("%s: %zu\n", path, match_count);
}