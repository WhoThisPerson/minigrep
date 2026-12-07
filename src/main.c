#include <stdlib.h>

#include "debug.h"
#include "args.h"
#include "matcher.h"
#include "file.h"


int main(int argc, char** argv) {

    OPTIONS opts = {0};

    if (process_args(argc, argv, &opts) != 0) return EXIT_FAILURE;

    debug("Ignore case: %d", opts.ignore_case);
    debug("Count: %d", opts.count);
    debug("Pattern: %s", opts.pattern);
    debug("Number of paths: %d", opts.path_count);
    debug("Paths:");
    for (int i = 0; i < opts.path_count; i++) {
        debug(" * %s", opts.paths[i]);
    }

    regex_t regex;
    if (compile_regex(&regex, opts.pattern, opts.ignore_case) != 0) {
        fprintf(stderr, "Error compiling regex pattern: %s\n", opts.pattern);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < opts.path_count; i++) {
        const char *path = opts.paths[i];
        // Simply skips the path if it cannot be processed, but logs an error message.
        if (process_path(path, &regex) != 0) {
            fprintf(stderr, "Error processing path: %s\n", path);
        }
    }

    free_regex(&regex);

    return EXIT_SUCCESS;
}