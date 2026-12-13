#ifndef SHELL_H
#define SHELL_H

#include "arena.h"
#include <stddef.h>

typedef struct {
    char **argv;
    size_t argc;
} Command;

int parse_command(const char *line, Arena *arena, Command *cmd);
int execute_command(const Command *cmd, int *should_exit);

#endif
