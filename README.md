
# Command Line To-Do List (C)

A robust and minimal command-line to-do list application written in C.  
It demonstrates clean separation of concerns, dynamic memory handling, and file-based persistence.

## Features

- Add tasks with descriptions
- List tasks with IDs and completion status
- Mark tasks as completed or not completed
- Delete tasks by ID
- Clear all tasks with confirmation
- Persistent storage using a text file
- Clean modular structure (CLI, core logic, storage)

## Project Structure

```
command-line-todo-c/
├── Makefile
├── LICENSE
├── README.md
├── include
│   ├── cli.h
│   ├── storage.h
│   └── todo.h
└── src
    ├── cli.c
    ├── main.c
    ├── storage.c
    └── todo.c
```

## Build Instructions

You need GCC or Clang and Make.

```bash
make
```

This generates:

```
./todo_cli
```

Clean build artifacts:

```bash
make clean
```

## Usage

Default storage file:

```bash
./todo_cli
```

Custom storage file:

```bash
./todo_cli my_tasks.txt
```

## CLI Commands

| Command            | Description |
|-------------------|-------------|
| `add <text>`      | Add a new task |
| `list`            | Show all tasks |
| `done <id>`       | Mark task as completed |
| `undone <id>`     | Mark task as not completed |
| `delete <id>`     | Delete a task |
| `clear`           | Remove all tasks (asks for confirmation) |
| `help`            | Show help |
| `quit` / `exit`   | Save and exit |

## Storage Format

Each line in the storage file is:

```
<id>|<completed>|<description>
```

Example:

```
1|0|Write the project README
2|1|Implement file persistence
```

## License

This project is licensed under the MIT License.
