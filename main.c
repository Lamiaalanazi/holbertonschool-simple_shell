#include "shell.h"

/**
 * main - simple UNIX command line interpreter
 * @ac: number of arguments (unused)
 * @av: arguments, av[0] is used in the error messages
 *
 * Return: exit status of the last command
 */
int main(int ac, char **av)
{
	shell_t sh = {NULL, NULL, NULL, 0, 0};
	size_t size = 0;
	int interactive = isatty(STDIN_FILENO);

	(void)ac;
	sh.name = av[0];
	while (1)
	{
		if (interactive)
		{
			printf("%s", PROMPT);
			fflush(stdout);
		}
		if (getline(&sh.line, &size, stdin) == -1)
			break;
		sh.count++;
		sh.args = split_line(sh.line);
		if (sh.args == NULL)
			continue;
		if (sh.args[0] != NULL && !run_builtin(&sh))
			run_command(&sh);
		free(sh.args);
		sh.args = NULL;
	}
	if (interactive)
		printf("\n");
	free(sh.line);
	return (sh.status);
}
