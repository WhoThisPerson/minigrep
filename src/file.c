#include <stdio.h>
#include <stdlib.h>

#include "file.h"
#include "matcher.h"

int process_path(const char *path, regex_t *regex) {

    struct stat path_stat;

    if (stat(path, &path_stat) != 0) {
        perror(path);
        return -1;
    }

    if (S_ISDIR(path_stat.st_mode)) {
        return process_directory(path, regex);

    } else if (S_ISREG(path_stat.st_mode)) {
        return process_file(path, regex);

    } 

    fprintf(stderr, "Unsupported file type: %s\n", path);
    return -1;
}

int process_file(const char *path, regex_t *regex) {

    return 0;
}

int process_directory(const char *path, regex_t *regex) {

    return 0;
}