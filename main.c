#include "shell.h"

/**
 * main - simple UNIX command line interpreter
 * @argc: number of arguments (unused)
 * @argv: array of arguments, argv[0] is used in error messages
 *
 * Return: exit status of the last command executed
 */
int main(int argc, char **argv)
{
	char *line = NULL, *cmd;
	size_t size = 0;
	unsigned int line_no = 0;
	int status = 0, interactive = isatty(STDIN_FILENO);

	(void)argc;
	while (1)
	{
		if (interactive)
		{
			printf(PROMPT);
			fflush(stdout);
		}
		if (getline(&line, &size, stdin) == -1)
			break;
		line_no++;
		cmd = strtok(line, DELIM);
		if (cmd == NULL)
			continue;
		if (strcmp(cmd, "exit") == 0)
		{
			free(line);
			exit(status);
		}
		if (strcmp(cmd, "env") == 0)
		{
			status = print_env();
			continue;
		}
		status = execute(cmd, argv[0], line_no);
	}
	if (interactive)
		printf("\n");
	free(line);
	return (status);
}
