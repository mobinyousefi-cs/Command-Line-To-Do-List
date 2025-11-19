/*
 * Project: Command Line To-Do List (C)
 * File: todo.c
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * License: MIT License (see LICENSE file for details)
 */

#include "todo.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void tasklist_grow(TaskList *list) {
    if (list->capacity == 0) {
        list->capacity = 8;
    } else {
        list->capacity *= 2;
    }

    Task *new_items = (Task *)realloc(list->items, list->capacity * sizeof(Task));
    if (!new_items) {
        fprintf(stderr, "[ERROR] Memory allocation failed in tasklist_grow()\n");
        exit(EXIT_FAILURE);
    }
    list->items = new_items;
}

void tasklist_init(TaskList *list) {
    if (!list) {
        return;
    }
    list->items    = NULL;
    list->size     = 0;
    list->capacity = 0;
    list->next_id  = 1;
}

void tasklist_free(TaskList *list) {
    if (!list) {
        return;
    }
    free(list->items);
    list->items    = NULL;
    list->size     = 0;
    list->capacity = 0;
}

Task *tasklist_add(TaskList *list, const char *title) {
    if (!list || !title) {
        return NULL;
    }
    if (list->size == list->capacity) {
        tasklist_grow(list);
    }

    Task *task = &list->items[list->size];
    task->id        = list->next_id++;
    task->completed = false;

    strncpy(task->title, title, TODO_MAX_TEXT - 1);
    task->title[TODO_MAX_TEXT - 1] = '\0';

    list->size++;
    return task;
}

Task *tasklist_find(TaskList *list, int id) {
    if (!list) {
        return NULL;
    }
    for (size_t i = 0; i < list->size; ++i) {
        if (list->items[i].id == id) {
            return &list->items[i];
        }
    }
    return NULL;
}

bool tasklist_remove(TaskList *list, int id) {
    if (!list) {
        return false;
    }
    for (size_t i = 0; i < list->size; ++i) {
        if (list->items[i].id == id) {
            /* Shift remaining elements left. */
            for (size_t j = i + 1; j < list->size; ++j) {
                list->items[j - 1] = list->items[j];
            }
            list->size--;
            return true;
        }
    }
    return false;
}

bool tasklist_mark_complete(TaskList *list, int id, bool completed) {
    Task *task = tasklist_find(list, id);
    if (!task) {
        return false;
    }
    task->completed = completed;
    return true;
}

void tasklist_clear(TaskList *list) {
    if (!list) {
        return;
    }
    list->size = 0;
}

void tasklist_print(const TaskList *list) {
    if (!list) {
        return;
    }
    if (list->size == 0) {
        printf("No tasks found. Use 'add <description>' to create one.\n");
        return;
    }

    printf("\nCurrent tasks:\n");
    printf("------------------------------\n");
    for (size_t i = 0; i < list->size; ++i) {
        const Task *task = &list->items[i];
        printf("[%c] %3d: %s\n",
               task->completed ? 'x' : ' ',
               task->id,
               task->title);
    }
}
