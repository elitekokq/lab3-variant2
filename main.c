#include <string.h>
#include "lab3.h"

int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "--strings") == 0) {
        run_string_menu();
        return 0;
    }
    if (argc == 2 && strcmp(argv[1], "--benchmark-strings") == 0) {
        return !benchmark_strings();
    }
    if (argc == 3 && strcmp(argv[1], "--strings-file") == 0) {
        show_file(argv[2]);
        return 0;
    }

    run_program(argc, argv);
    return 0;
}
