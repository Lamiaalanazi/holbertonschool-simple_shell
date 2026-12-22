#include "shell.h"

/**
 * print_error - prints an error the way sh does
 * @sh: state of the shell
 * @message: description of the error
 */
void print_error(shell_t *sh, const char *message)
{
	fprintf(stderr, "%s: %u: %s: %s\n",
		sh->name, sh->count, sh->args[0], message);
}

/**
 * run_command - finds a command, executes it and waits for it
 * @sh: state of the shell, status is updated
 */
void run_command(shell_t *sh)
{
	char *path = find_command(sh->args[0]);
	pid_t pid;
	int wstatus;

	if (path == NULL)
	{
		sh->status = (errno == EACCES) ? 126 : 127;
		print_error(sh, errno == EACCES ? "Permission denied" : "not found");
		return;
	}
	pid = fork();
	if (pid == -1)
	{
		perror(sh->name);
		sh->status = 2;
	}
	else if (pid == 0)
	{
		execve(path, sh->args, environ);
		perror(sh->name);
		free(path);
		free(sh->args);
		free(sh->line);
		_exit(126);
	}
	else if (waitpid(pid, &wstatus, 0) != -1)
	{
		if (WIFEXITED(wstatus))
			sh->status = WEXITSTATUS(wstatus);
		else if (WIFSIGNALED(wstatus))
			sh->status = 128 + WTERMSIG(wstatus);
	}
	free(path);
}
