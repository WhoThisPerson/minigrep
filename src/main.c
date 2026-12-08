#include <stdlib.h>

#include "debug.h"
#include "args.h"
#include "matcher.h"
#include "file.h"
#include "output.h"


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

    RESULTS res;

    for (int i = 0; i < opts.path_count; i++) {
        const char *path = opts.paths[i];
        res = process_path(path, &opts, &regex);
        
        // Simply skips the path if it cannot be processed, but logs an error message.
        if (res.error_occurred) fprintf(stderr, "Error processing path: %s\n", path);

        debug("Successfully processed path: %s", path);

    }

    free_regex(&regex);

    return EXIT_SUCCESS;
}