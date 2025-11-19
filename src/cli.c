/*
 * Project: Command Line To-Do List (C)
 * File: cli.c
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * License: MIT License (see LICENSE file for details)
 */

#include "cli.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "storage.h"
#include "todo.h"

static void trim_newline(char *s) {
    if (!s) {
        return;
    }
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        --len;
    }
}

static void print_banner(void) {
    printf("===============================================================\n");
    printf("  Command Line To-Do List (C)\n");
    printf("  Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)\n");
    printf("===============================================================\n");
}

static void print_help(void) {
    printf("Available commands:\n");
    printf("  add <description>   - Add a new task\n");
    printf("  list                - List all tasks\n");
    printf("  done <id>           - Mark a task as completed\n");
    printf("  undone <id>         - Mark a task as not completed\n");
    printf("  delete <id>         - Delete a task by id\n");
    printf("  clear               - Remove all tasks (asks for confirmation)\n");
    printf("  help                - Show this help message\n");
    printf("  quit / exit         - Save and exit the program\n");
}

static bool parse_id(const char *arg, int *out_id) {
    if (!arg || !out_id) {
        return false;
    }

    char *endptr = NULL;
    long  value  = strtol(arg, &endptr, 10);
    if (endptr == arg || *endptr != '\0') {
        return false;
    }
    if (value <= 0 || value > INT_MAX) {
        return false;
    }

    *out_id = (int)value;
    return true;
}

static bool handle_add(TaskList *list, const char *args, const char *storage_path) {
    if (!args || args[0] == '\0') {
        printf("Usage: add <description>\n");
        return false;
    }

    Task *task = tasklist_add(list, args);
    if (!task) {
        fprintf(stderr, "Failed to add task.\n");
        return false;
    }
    printf("Added task %d.\n", task->id);

    if (!storage_save(storage_path, list)) {
        fprintf(stderr, "Warning: failed to save tasks to '%s'.\n", storage_path);
    }
    return true;
}

static bool handle_done(TaskList *list,
                        const char *args,
                        const char *storage_path,
                        bool completed) {
    int id;
    if (!parse_id(args, &id)) {
        printf("Usage: %s <id>\n", completed ? "done" : "undone");
        return false;
    }

    if (!tasklist_mark_complete(list, id, completed)) {
        printf("Task with id %d not found.\n", id);
        return false;
    }
    printf("Task %d marked as %s.\n", id,
           completed ? "completed" : "not completed");

    if (!storage_save(storage_path, list)) {
        fprintf(stderr, "Warning: failed to save tasks to '%s'.\n", storage_path);
    }
    return true;
}

static bool handle_delete(TaskList *list, const char *args, const char *storage_path) {
    int id;
    if (!parse_id(args, &id)) {
        printf("Usage: delete <id>\n");
        return false;
    }

    if (!tasklist_remove(list, id)) {
        printf("Task with id %d not found.\n", id);
        return false;
    }
    printf("Task %d deleted.\n", id);

    if (!storage_save(storage_path, list)) {
        fprintf(stderr, "Warning: failed to save tasks to '%s'.\n", storage_path);
    }
    return true;
}

static bool handle_clear(TaskList *list, const char *storage_path) {
    char answer[8];
    printf("Are you sure you want to remove all tasks? (y/n): ");
    if (!fgets(answer, sizeof(answer), stdin)) {
        printf("Aborted.\n");
        return false;
    }
    trim_newline(answer);

    if (answer[0] != 'y' && answer[0] != 'Y') {
        printf("Aborted.\n");
        return false;
    }

    tasklist_clear(list);
    printf("All tasks removed.\n");

    if (!storage_save(storage_path, list)) {
        fprintf(stderr, "Warning: failed to save tasks to '%s'.\n", storage_path);
    }
    return true;
}

int cli_run(const char *storage_path) {
    TaskList list;
    tasklist_init(&list);

    if (!storage_load(storage_path, &list)) {
        fprintf(stderr, "Failed to load tasks from '%s'.\n", storage_path);
        tasklist_free(&list);
        return EXIT_FAILURE;
    }

    print_banner();
    printf("Using storage file: %s\n", storage_path);
    printf("Loaded %zu task(s). Type 'help' for available commands.\n", list.size);

    char input[512];

    while (1) {
        printf("\n> ");
        if (!fgets(input, sizeof(input), stdin)) {
            printf("\nEnd of input detected. Exiting...\n");
            break;
        }

        trim_newline(input);

        if (input[0] == '\0') {
            continue; /* ignore empty lines */
        }

        char command[32];
        char args[480];
        command[0] = '\0';
        args[0]    = '\0';

        int count = sscanf(input, "%31s %479[^\n]", command, args);
        if (count <= 0) {
            continue;
        }

        if (strcmp(command, "add") == 0) {
            handle_add(&list, (count >= 2) ? args : "", storage_path);
        } else if (strcmp(command, "list") == 0) {
            tasklist_print(&list);
        } else if (strcmp(command, "done") == 0) {
            handle_done(&list, (count >= 2) ? args : "", storage_path, true);
        } else if (strcmp(command, "undone") == 0) {
            handle_done(&list, (count >= 2) ? args : "", storage_path, false);
        } else if (strcmp(command, "delete") == 0) {
            handle_delete(&list, (count >= 2) ? args : "", storage_path);
        } else if (strcmp(command, "clear") == 0) {
            handle_clear(&list, storage_path);
        } else if (strcmp(command, "help") == 0) {
            print_help();
        } else if (strcmp(command, "quit") == 0 || strcmp(command, "exit") == 0) {
            printf("Saving tasks and exiting...\n");
            if (!storage_save(storage_path, &list)) {
                fprintf(stderr, "Warning: failed to save tasks to '%s'.\n", storage_path);
            }
            break;
        } else {
            printf("Unknown command: '%s'. Type 'help' for a list of commands.\n",
                   command);
        }
    }

    tasklist_free(&list);
    return EXIT_SUCCESS;
}
