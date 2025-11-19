/*
 * Project: Command Line To-Do List (C)
 * File: main.c
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * License: MIT License (see LICENSE file for details)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cli.h"

int main(int argc, char *argv[]) {
    const char *storage_path = "tasks.txt";

    if (argc > 2) {
        fprintf(stderr, "Usage: %s [storage_file]\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (argc == 2) {
        storage_path = argv[1];
    }

    return cli_run(storage_path);
}
