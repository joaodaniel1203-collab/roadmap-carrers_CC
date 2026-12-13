#define _POSIX_C_SOURCE 200809L

#include "shell.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_ARGS 64

typedef struct {
    const char *title;
    const char *goal;
    const char *exercise;
} LearningModule;

static const LearningModule learning_modules[] = {
    {
        "Fundamentos de C",
        "Tipos, funcoes, arrays, structs, headers e organizacao em arquivos.",
        "Separe uma funcao deste shell em um novo arquivo .c/.h e compile pelo Makefile."
    },
    {
        "Ponteiros e memoria",
        "Enderecos, ponteiros, strings, tempo de vida e ownership manual.",
        "Implemente uma funcao que duplica uma string, trate falha de alocacao e libere a memoria."
    },
    {
        "Compilacao e depuracao",
        "Preprocessador, compilacao, linker, warnings, Make e depurador.",
        "Compile com -Wall -Wextra -Werror e use gdb para acompanhar parse_command."
    },
    {
        "Arquitetura e desempenho",
        "CPU, registradores, cache, alinhamento, latencia e medicao.",
        "Meça duas implementacoes de uma operacao simples e explique como evitou uma medicao enganosa."
    },
    {
        "Linux e processos",
        "Processos, descritores de arquivo, sinais, syscalls e ciclo fork/exec/wait.",
        "Rastreie com strace o que acontece quando este shell executa ls."
    },
    {
        "Gerencia de memoria",
        "Alocacao, alinhamento, fragmentacao, arenas, heap e ferramentas de diagnostico.",
        "Adicione testes para arena_alloc: alocacao valida, capacidade esgotada e arena_reset."
    },
    {
        "Concorrencia",
        "Threads, mutexes, condicoes de corrida, atomics e sincronizacao.",
        "Crie um programa separado com duas threads e proteja um contador compartilhado."
    },
    {
        "Redes e protocolos",
        "Sockets, TCP/UDP, framing, timeouts e formatos de protocolo.",
        "Construa um cliente TCP pequeno que envie uma linha e trate conexao encerrada."
    },
    {
        "Confiabilidade e seguranca",
        "Validacao de entrada, erros, limites, testes, sanitizers e revisao de codigo.",
        "Revise os limites de argumentos e entradas longas do parser; escreva testes para os casos extremos."
    },
    {
        "Portfolio e especializacao",
        "Projetos demonstraveis e trilhas em sistemas operacionais, embarcados, bancos, compiladores ou runtime.",
        "Evolua este shell com pipes ou redirecionamento, documente as decisoes e publique testes reproduziveis."
    }
};

static void mostrar_ajuda(void) {
    printf("Comandos do mini-shell:\n"
           "  ajuda                 mostra esta ajuda\n"
           "  trilha                mostra etapas para aprender baixo nivel\n"
           "  aula <numero>         mostra conteudo e exercicio de uma etapa\n"
           "  guia [1-9]            mostra informacoes sobre a carreira\n"
           "  cd <diretorio>        muda o diretorio atual\n"
           "  exit                  encerra o mini-shell\n"
           "  <comando do sistema>  executa um programa, por exemplo: ls, pwd, gcc\n");
}

static void mostrar_trilha(void) {
    const size_t module_count = sizeof(learning_modules) / sizeof(learning_modules[0]);

    printf("Trilha de desenvolvimento de baixo nivel (%zu etapas):\n", module_count);
    for (size_t i = 0; i < module_count; i++) {
        printf("  %zu. %s\n", i + 1, learning_modules[i].title);
    }
    printf("Use: aula <numero> (por exemplo: aula 1)\n");
}

static void mostrar_aula(const char *argument) {
    const size_t module_count = sizeof(learning_modules) / sizeof(learning_modules[0]);
    char *end = NULL;
    long number;

    if (!argument) {
        fprintf(stderr, "Uso: aula <numero de 1 a %zu>\n", module_count);
        return;
    }

    errno = 0;
    number = strtol(argument, &end, 10);
    if (errno != 0 || end == argument || *end != '\0' ||
        number < 1 || (size_t)number > module_count) {
        fprintf(stderr, "Numero de aula invalido. Use um valor de 1 a %zu.\n", module_count);
        return;
    }

    const LearningModule *module = &learning_modules[number - 1];
    printf("\nAula %ld: %s\n"
           "  Aprenda: %s\n"
           "  Pratique: %s\n\n",
           number, module->title, module->goal, module->exercise);
}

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
    static void mostrar_guia_baixo_nivel(const char *filtro) {
    static const char *const perguntas[9] = {
        "1- O que e?\n"
        "   Area que constroi software proximo ao hardware e ao kernel: sistemas\n"
        "   operacionais, compiladores, drivers, bancos de dados e embarcados.\n",

        "2- O que a pessoa faz no dia a dia?\n"
        "   Gerencia memoria manualmente, depura travamentos com gdb/sanitizadores,\n"
        "   otimiza uso de cache/CPU, escreve parsers e chamadas de sistema (syscalls).\n",

        "3- Que problemas essa area resolve?\n"
        "   Reduz latencia e consumo de RAM, evita corrupcao de memoria e garante\n"
        "   previsibilidade onde linguagens gerenciadas nao alcancam.\n",

        "4- Cargos e Salarios (referencia Brasil / CLT):\n"
        "   Estagio: R$ 1.800 - R$ 3.500 | Junior: R$ 4.500 - R$ 7.500\n"
        "   Pleno: R$ 8.500 - R$ 14.000  | Senior/Staff: R$ 15.000 - R$ 28.000+\n",

        "5- Que tipo de pessoa costuma gostar?\n"
        "   Quem gosta de entender como as coisas funcionam por dentro, curte\n"
        "   detalhes, depuracao paciente e ver ganho real de desempenho.\n",

        "6- O que preciso saber?\n"
        "   Linguagens: C, C++, Rust e nocoes de Assembly.\n"
        "   Materias: Arquitetura de Computadores, SO, Compiladores, Estruturas de Dados.\n"
        "   Ferramentas: Linux, gcc/clang, make/cmake, gdb, valgrind e sanitizers.\n",

        "7- Onde trabalha?\n"
        "   Big techs, empresas de embarcados/automotivo/aeroespacial, fintechs de\n"
        "   alta frequencia, fabricantes de chips, seguranca e motores de banco/jogos.\n",

        "8- Como comeco? (3 passos + recursos)\n"
        "   1) Domine ponteiros, structs e memoria em C no Linux.\n"
        "   2) Compile sempre com -Wall -Wextra -fsanitize=address,undefined.\n"
        "   3) Construa projetos de sistema (shell, alocador, servidor HTTP).\n"
        "   Recursos: OSTEP (Operating Systems: Three Easy Pieces) e K&R (The C Programming Language).\n",

        "9- O que eu construi?\n"
        "   Projeto: 01-baixo-nivel/projeto/mini-shell_arena (msh)\n"
        "   Aprendizado: ciclo fork/execvp/waitpid, built-ins (cd/exit/guia), sinais\n"
        "   (SIGINT) e alocacao em Arena alinhada com reset em O(1).\n"
    };

    printf("\n=== roadmap-carrers_CC | 01-baixo-nivel ===\n\n");

    if (filtro) {
        int idx = filtro[0] - '1';
        if (filtro[1] == '\0' && idx >= 0 && idx < 9) {
            printf("%s\n", perguntas[idx]);
            return;
        }
        fprintf(stderr, "Uso: guia [1-9]\n\n");
        return;
    }

    for (size_t i = 0; i < 9; i++) {
        printf("%s\n", perguntas[i]);
    }
}



int execute_command(const Command *cmd, int *should_exit) {
    if (cmd->argc == 0) {
        return 0;
    }

    if (strcmp(cmd->argv[0], "ajuda") == 0 || strcmp(cmd->argv[0], "help") == 0) {
        mostrar_ajuda();
        return 0;
    }

    if (strcmp(cmd->argv[0], "trilha") == 0 || strcmp(cmd->argv[0], "roadmap") == 0) {
        mostrar_trilha();
        return 0;
    }

    if (strcmp(cmd->argv[0], "aula") == 0 || strcmp(cmd->argv[0], "lesson") == 0) {
        mostrar_aula(cmd->argc > 1 ? cmd->argv[1] : NULL);
        return 0;
    }

    if (strcmp(cmd->argv[0], "exit") == 0) {
        *should_exit = 1;
        return 0;
    }

     if (strcmp(cmd->argv[0], "guia") == 0) {
        const char *filtro = cmd->argc > 1 ? cmd->argv[1] : NULL;
        mostrar_guia_baixo_nivel(filtro);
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

   
