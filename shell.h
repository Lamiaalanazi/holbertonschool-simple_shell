#ifndef SHELL_H
#define SHELL_H

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define PROMPT "($) "
#define DELIMS " \t\n"

/**
 * struct shell_s - state of the running shell
 * @name: name the shell was started with (argv[0])
 * @line: last line read from the input
 * @args: words of the current command, NULL terminated
 * @count: number of lines read so far
 * @status: exit status of the last command
 */
typedef struct shell_s
{
	char *name;
	char *line;
	char **args;
	unsigned int count;
	int status;
} shell_t;

extern char **environ;

/* parser.c */
char **split_line(char *line);

/* path.c */
char *get_env_value(const char *name);
char *find_command(char *cmd);

/* execute.c */
void print_error(shell_t *sh, const char *message);
void run_command(shell_t *sh);

/* builtins.c */
int run_builtin(shell_t *sh);

#endif /* SHELL_H */
