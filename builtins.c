#include "shell.h"

/**
 * run_builtin - Handles shell built-in commands
 * @sh: Current shell state
 *
 * Return: 1 if handled, 0 otherwise
 */
int run_builtin(shell_t *sh)
{
	int status;
	int i;

	if (strcmp(sh->args[0], "exit") == 0)
	{
		status = sh->status;
		free(sh->args);
		free(sh->line);
		exit(status);
	}

	if (strcmp(sh->args[0], "env") == 0)
	{
		for (i = 0; environ[i] != NULL; i++)
			printf("%s\n", environ[i]);
		sh->status = 0;
		return (1);
	}

	return (0);
}
