/*
 * Project: Command Line To-Do List (C)
 * File: storage.c
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * License: MIT License (see LICENSE file for details)
 */

#include "storage.h"

#include <stdio.h>

bool storage_load(const char *path, TaskList *list) {
    if (!path || !list) {
        return false;
    }

    FILE *f = fopen(path, "r");
    if (!f) {
        /* It's fine if the file does not exist yet; we start with an empty list. */
        return true;
    }

    int  id, completed_int;
    char title[TODO_MAX_TEXT];
    int  max_id = 0;

    while (!feof(f)) {
        /* Each line: id|completed|title */
        char buffer[TODO_MAX_TEXT + 32];
        if (!fgets(buffer, sizeof(buffer), f)) {
            break;
        }
        if (buffer[0] == '\0' || buffer[0] == '\n') {
            continue;
        }

        if (sscanf(buffer, "%d|%d|%255[^\n]", &id, &completed_int, title) >= 2) {
            Task *task = tasklist_add(list, title);
            if (!task) {
                fclose(f);
                return false;
            }
            task->id        = id;
            task->completed = completed_int ? true : false;

            if (id > max_id) {
                max_id = id;
            }
        }
    }

    if (max_id >= list->next_id) {
        list->next_id = max_id + 1;
    }

    fclose(f);
    return true;
}

bool storage_save(const char *path, const TaskList *list) {
    if (!path || !list) {
        return false;
    }

    FILE *f = fopen(path, "w");
    if (!f) {
        perror("Failed to open storage file for writing");
        return false;
    }

    for (size_t i = 0; i < list->size; ++i) {
        const Task *task = &list->items[i];
        fprintf(f, "%d|%d|%s\n",
                task->id,
                task->completed ? 1 : 0,
                task->title);
    }

    fclose(f);
    return true;
}
