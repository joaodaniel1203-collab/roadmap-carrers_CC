#include "arena.h"
#include "shell.h"
#include <signal.h>
#include <stdio.h>

#define LINE_BUF 4096
#define COMMAND_ARENA_SIZE (64 * 1024)

int main(void) {
    signal(SIGINT, SIG_IGN);

    Arena cmd_arena;
    if (arena_init(&cmd_arena, COMMAND_ARENA_SIZE) != 0) {
        fprintf(stderr, "Erro ao inicializar arena\n");
        return 1;
    }

    char line[LINE_BUF];
    int should_exit = 0;

    while (!should_exit) {
        printf("msh> ");
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin)) {
            putchar('\n');
            break;
        }

        Command cmd = {0};
        if (parse_command(line, &cmd_arena, &cmd) == 0) {
            execute_command(&cmd, &should_exit);
        } else {
            fprintf(stderr, "Erro: comando excedeu a arena\n");
        }

        arena_reset(&cmd_arena);
    }

    arena_destroy(&cmd_arena);
    return 0;
}
