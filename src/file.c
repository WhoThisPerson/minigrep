#include <stdio.h>
#include <stdlib.h>

#include "file.h"
#include "matcher.h"
#include "debug.h"
#include "output.h"

RESULTS process_path(const char *path, const OPTIONS *opts, regex_t *regex) {

    struct stat path_stat;

    RESULTS results = {0, 0, 0, FALSE};

    if (stat(path, &path_stat) != 0) {
        perror(path);
        results.error_occurred = TRUE;
        return results;
    }

    if (S_ISDIR(path_stat.st_mode)) {
        return process_directory(path, opts, regex);

    } else if (S_ISREG(path_stat.st_mode)) {
        return process_file(path, opts, regex);

    } 

    fprintf(stderr, "Unsupported file type: %s\n", path);

    return results;
}

RESULTS process_file(const char *path, const OPTIONS *opts, regex_t *regex) {

    RESULTS results = {0, 0, 0, FALSE};

    FILE *file = fopen(path, "r");

    if (file == NULL) {
        perror(path);
        results.error_occurred = TRUE;
        return results;
    }

    char *line = NULL;
    size_t len = 0;
    regmatch_t match;
    int match_status = 0;

    while (getline(&line, &len, file) != -1) {
        results.line_count++;

        match_status = match_line(regex, line, &match);

        if (match_status == 0) {
            debug("Match found in file %s on line %zu", path, results.line_count);
            results.match_count++;

            if (!opts->count) {
                print_match(path, results.line_count, line, &match);
            }

        } else if (match_status != REG_NOMATCH) {
            results.error_occurred = TRUE;
            debug("Error matching line %zu in file %s", results.line_count, path);
            break;
        }
    }

    if (ferror(file)) {
        perror(path);
        results.error_occurred = TRUE;
    }

    if (opts->count) {
        print_count(path, results.match_count);
    }

    free(line);
    fclose(file);

    return results;
}

RESULTS process_directory(const char *path, const OPTIONS *opts, regex_t *regex) {

    RESULTS results = {0, 0, 0, FALSE};
    return results;
}