#include <stdio.h>
#include <stdlib.h>

#include "file.h"
#include "matcher.h"
#include "debug.h"
#include "output.h"

RESULTS process_path(const char *path, const OPTIONS *opts, regex_t *regex) {

    struct stat path_stat;

    RESULTS results = {0, 0, 0, FALSE};

    if (lstat(path, &path_stat) != 0) {
        perror(path);
        results.error_occurred = TRUE;
        return results;
    }

    if (S_ISDIR(path_stat.st_mode)) {
        if (!opts->recursive) {
            fprintf(stderr, "Directory %s specified without --recursive flag\n", path);
            results.error_occurred = TRUE;
            return results;
        }

        return process_directory(path, opts, regex);

    } else if (S_ISREG(path_stat.st_mode)) {
        return process_file(path, opts, regex);

    } 

    fprintf(stderr, "Unsupported file type: %s\n", path);
    results.error_occurred = TRUE;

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
    ssize_t bytes_read;

    while ((bytes_read = getline(&line, &len, file)) != -1) {
        results.line_count++;

        match_status = match_line(regex, line, &match);

        if (match_status == 0) {
            debug("Match found in file %s on line %zu", path, results.line_count);
            results.match_count++;

            if (!opts->count) {
                print_match(path, results.line_count, line, bytes_read, &match);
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

    if (results.match_count > 0) results.file_with_matches++;

    free(line);
    if (fclose(file) != 0) {
        perror(path);
        results.error_occurred = TRUE;
    }

    return results;
}

RESULTS process_directory(const char *path, const OPTIONS *opts, regex_t *regex) {

    RESULTS results = {0, 0, 0, FALSE};

    DIR *dir = opendir(path);

    if (dir == NULL) {
        perror(path);
        results.error_occurred = TRUE;
        return results;
    }

    struct dirent *entry;
    RESULTS subdir_results;
    int written;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char full_path[PATH_MAX];

        written = snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

        if (written < 0 || written >= sizeof(full_path)) {
            fprintf(stderr, "Path too long: %s/%s\n", path, entry->d_name);
            results.error_occurred = TRUE;
            continue;
        }

        subdir_results = process_path(full_path, opts, regex);

        results.match_count += subdir_results.match_count;
        results.line_count += subdir_results.line_count;
        results.file_with_matches += subdir_results.file_with_matches;
        if (subdir_results.error_occurred) {
            results.error_occurred = TRUE;
            debug("Error processing path: %s", full_path);
        }
    }

    if (closedir(dir) != 0) {
        perror(path);
        results.error_occurred = TRUE;
    }

    return results;
}