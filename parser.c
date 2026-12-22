#include "shell.h"

/**
 * split_line - splits a line into words
 * @line: line to split, it is modified by strtok
 *
 * Return: NULL terminated array of words, or NULL if malloc fails
 */
char **split_line(char *line)
{
	char **words, *word;
	size_t i = 0;

	/* n characters hold at most n / 2 + 1 words, plus the final NULL */
	words = malloc(sizeof(char *) * (strlen(line) / 2 + 2));
	if (words == NULL)
	{
		perror("malloc");
		return (NULL);
	}
	word = strtok(line, DELIMS);
	while (word != NULL)
	{
		words[i] = word;
		i++;
		word = strtok(NULL, DELIMS);
	}
	words[i] = NULL;
	return (words);
}
