#include "args.h"

const struct option long_options[] = {
    {"ignore-case", no_argument, NULL, 'i'},
    {"count",       no_argument, NULL, 'c'},
    {"help",        no_argument, NULL, 'h'},
    {"recursive",   no_argument, NULL, 'r'},
    {NULL,          0,           NULL,  0}
};

void print_usage(const char *program) {
    fprintf(stderr,
        "Usage: %s [OPTIONS] PATTERN FILE...\n"
        "\n"
        "Options:\n"
        "  -i, --ignore-case    Case-insensitive matching\n"
        "  -c, --count          Print the number of matching lines\n"
        "  -h, --help           Show this help message and exit\n"
        "  -r, --recursive       Recursively search directories (Must be included for directory processing)\n",
        program
    );
}

int process_args(int argc, char** argv, OPTIONS* opts) {
    int opt;
    int option_index = 0;

    while ((opt = getopt_long(argc, argv, "ichr", long_options, &option_index)) != -1) {
        switch (opt) {
            case 'i':
                opts->ignore_case = TRUE;
                break;
            case 'c':
                opts->count = TRUE;
                break;
            case 'h':
                print_usage(argv[0]);
                return 0;
            case 'r':
                opts->recursive = TRUE;
                break;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }

    // First non-option argument is the pattern
    if (optind >= argc) {
        print_usage(argv[0]);
        return 1;
    }

    opts->pattern = argv[optind];
    optind++;

    // Remaining args are paths
    opts->path_count = argc - optind;
    opts->paths = &argv[optind];

    return 0;
}