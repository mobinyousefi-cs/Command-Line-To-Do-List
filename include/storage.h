#ifndef STORAGE_H
#define STORAGE_H

/*
 * Project: Command Line To-Do List (C)
 * File: storage.h
 * Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
 * License: MIT License (see LICENSE file for details)
 */

#include <stdbool.h>

#include "todo.h"

/* Load tasks from a file into an already-initialized TaskList. */
bool storage_load(const char *path, TaskList *list);

/* Persist tasks from TaskList to a file (overwrites the file). */
bool storage_save(const char *path, const TaskList *list);

#endif /* STORAGE_H */
