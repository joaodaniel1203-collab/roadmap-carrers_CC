# Mini Shell com Arena

Um mini-shell interativo escrito em C para estudar fundamentos de desenvolvimento de baixo nível: parsing de comandos, processos no Linux e gerenciamento manual de memória.

O projeto também oferece uma trilha interativa com tópicos e exercícios de estudo. É um projeto didático e não pretende substituir um shell completo como Bash.

## Funcionalidades

- Lê comandos interativamente no prompt `msh>`.
- Executa programas disponíveis no sistema, como `ls`, `pwd` e `gcc`.
- Implementa os comandos internos `cd`, `exit`, `ajuda`, `guia`, `trilha` e `aula`.
- Divide a linha digitada em argumentos separados por espaços e tabs.
- Usa `fork`, `execvp` e `waitpid` para iniciar e aguardar programas externos.
- Usa uma arena de memória para armazenar os dados de cada comando e reutilizar essa memória no próximo.

## Requisitos

- Linux ou outro ambiente compatível com as interfaces POSIX usadas pelo projeto.
- GCC.
- Make.

## Compilação

No terminal, entre na pasta do projeto:

```bash
cd projeto/mini-shell_arena
```

Compile com:

```bash
make
```

O executável gerado se chama `msh`. Para removê-lo e compilar novamente:

```bash
make clean
make
```

## Como usar

Inicie o programa:

```bash
./msh
```

No prompt `msh>`, experimente:

```text
ajuda
trilha
aula 1
guia
pwd
ls
cd /tmp
pwd
exit
```

`ajuda` mostra os comandos internos. `trilha` lista as etapas de aprendizado, e `aula <numero>` mostra o conteúdo e um exercício de uma etapa, de 1 a 10. `guia` mostra informações sobre a carreira; `guia <numero>`, de 1 a 9, mostra uma seção específica.

`cd` muda o diretório do próprio mini-shell. Os demais comandos de sistema são executados como processos externos. Digite `exit` para sair.

## Estrutura do projeto

```text
mini-shell_arena/
├── include/
│   ├── arena.h
│   └── shell.h
├── src/
│   ├── arena.c
│   ├── main.c
│   └── shell.c
└── Makefile
```

- `src/main.c`: inicializa a arena e coordena o ciclo de leitura e execução dos comandos.
- `src/shell.c`: interpreta comandos, implementa os comandos internos e inicia programas externos.
- `src/arena.c`: implementa a alocação, reutilização e liberação da arena.
- `include/arena.h` e `include/shell.h`: declaram as estruturas e funções compartilhadas entre os arquivos C.
- `Makefile`: define como compilar e limpar o executável.

## Limitações atuais

Este é um shell simples. A linha é separada apenas por espaços e tabs; aspas e agrupamento de argumentos não são interpretados. Pipes (`|`), redirecionamentos (`>`), variáveis de ambiente (`$HOME`) e expansão de `~` também não estão implementados.

## Conceitos para explorar

Use o código como ponto de partida para estudar C, ponteiros, organização entre arquivos `.c` e `.h`, processos Unix, chamadas de sistema e gerenciamento de memória. A trilha interativa pode ser consultada com `trilha` dentro do programa.
