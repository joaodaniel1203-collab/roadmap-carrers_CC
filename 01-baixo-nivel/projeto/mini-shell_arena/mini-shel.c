#include <stdio.h>
/* Entrada (stdin)
      |
Lexer / Parser Executor ---> AST / Lista de Estágios (cmd, argv, redirects, pipe)
      |
Executor / Scheduler
    |-->Built-in? altera estado do próprio processo (cwd, env, exit)
    |--> Externo? cria processos (fork), liga FDs (pipe/dup2), aguarda (waitpid)
*/

int main() {
    printf("Hello, World!\n");
    return 0;
}