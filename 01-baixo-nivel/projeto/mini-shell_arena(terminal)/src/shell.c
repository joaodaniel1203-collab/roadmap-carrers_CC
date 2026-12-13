#define _POSIX_C_SOURCE 200809L

#include "shell.h"
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_ARGS 64

int parse_command(const char *line, Arena *arena, Command *cmd) {
    size_t len = strlen(line) + 1;
    char *copy = arena_alloc(arena, len);
    char **argv = arena_alloc(arena, sizeof(char *) * MAX_ARGS);
    if (!copy || !argv) {
        return -1;
    }

    memcpy(copy, line, len);

    size_t count = 0;
    char *saveptr = NULL;
    char *token = strtok_r(copy, " \t\r\n", &saveptr);

    while (token && count < MAX_ARGS - 1) {
        argv[count++] = token;
        token = strtok_r(NULL, " \t\r\n", &saveptr);
    }

    argv[count] = NULL;
    cmd->argv = argv;
    cmd->argc = count;
    return 0;
}

int execute_command(const Command *cmd, int *should_exit) {
    if (cmd->argc == 0) {
        return 0;
    }

    if (strcmp(cmd->argv[0], "exit") == 0) {
        *should_exit = 1;
        return 0;
    }

    if (strcmp(cmd->argv[0], "cd") == 0) {
        const char *target = cmd->argc > 1 ? cmd->argv[1] : "/";
        if (chdir(target) != 0) {
            perror("cd");
            return -1;
        }
        return 0;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        execvp(cmd->argv[0], cmd->argv);
        perror(cmd->argv[0]);
        _exit(127);
    }

    int status = 0;
    waitpid(pid, &status, 0);
    return status;
}
