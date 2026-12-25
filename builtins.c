#include "shell.h"

/**
 * run_builtin - Handles shell built-in commands
 * @sh: Current shell state
 *
 * Return: 0 if command is not a built-in
 */
int run_builtin(shell_t *sh)
{
	int status;

	if (strcmp(sh->args[0], "exit") == 0)
	{
		status = sh->status;
		free(sh->args);
		free(sh->line);
		exit(status);
	}
	return (0);
}
