#ifndef TODO_H
#define TODO_H

/*
 * Project: Command Line To-Do List (C)
 * File: todo.h
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * License: MIT License (see LICENSE file for details)
 */

#include <stdbool.h>
#include <stddef.h>

#define TODO_MAX_TEXT 256

typedef struct {
    int  id;
    char title[TODO_MAX_TEXT];
    bool completed;
} Task;

typedef struct {
    Task  *items;
    size_t size;
    size_t capacity;
    int    next_id;
} TaskList;

/* Lifecycle */
void  tasklist_init(TaskList *list);
void  tasklist_free(TaskList *list);

/* CRUD operations */
Task *tasklist_add(TaskList *list, const char *title);
Task *tasklist_find(TaskList *list, int id);
bool  tasklist_remove(TaskList *list, int id);
bool  tasklist_mark_complete(TaskList *list, int id, bool completed);
void  tasklist_clear(TaskList *list);

/* Presentation */
void  tasklist_print(const TaskList *list);

#endif /* TODO_H */
