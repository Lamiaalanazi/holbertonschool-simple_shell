#include "shell.h"

/**
 * get_env_value - finds the value of an environment variable
 * @name: name of the variable
 *
 * Return: pointer to the value, or NULL if it is not set
 */
char *get_env_value(const char *name)
{
	size_t len = strlen(name);
	int i;

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
	}
	return (NULL);
}

/**
 * is_executable - checks if a path is a regular file we can execute
 * @path: path to check
 *
 * Return: 1 if it can be executed, 0 otherwise
 */
static int is_executable(const char *path)
{
	struct stat st;

	if (stat(path, &st) != 0 || !S_ISREG(st.st_mode))
		return (0);
	return (access(path, X_OK) == 0);
}

/**
 * search_path - looks for a command in the directories of PATH
 * @cmd: name of the command
 *
 * Return: malloc'd full path, or NULL if the command is not found
 */
static char *search_path(const char *cmd)
{
	char *dir = get_env_value("PATH"), *full;
	size_t len;

	if (dir == NULL)
		return (NULL);
	full = malloc(strlen(dir) + strlen(cmd) + 3);
	if (full == NULL)
		return (NULL);
	while (1)
	{
		len = strcspn(dir, ":");
		if (len == 0)
			strcpy(full, "."); /* empty entry: current directory */
		else
		{
			memcpy(full, dir, len);
			full[len] = '\0';
		}
		strcat(full, "/");
		strcat(full, cmd);
		if (is_executable(full))
			return (full);
		if (dir[len] == '\0')
			break;
		dir += len + 1;
	}
	free(full);
	errno = ENOENT;
	return (NULL);
}

/**
 * find_command - finds the file to execute for a command
 * @cmd: command typed by the user
 *
 * Return: malloc'd path, or NULL with errno set if it can't be executed
 */
char *find_command(char *cmd)
{
	struct stat st;

	errno = ENOENT;
	if (strchr(cmd, '/') == NULL)
		return (search_path(cmd));
	if (stat(cmd, &st) != 0)
		return (NULL);
	if (!is_executable(cmd))
	{
		errno = EACCES;
		return (NULL);
	}
	return (strdup(cmd));
}
