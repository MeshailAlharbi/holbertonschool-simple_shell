#include "shell.h"

/**
 * execute - run a command in a child process and wait for it
 * @cmd: the command typed by the user
 * @name: name of the shell (argv[0])
 * @line_no: number of the current input line
 *
 * Return: exit status of the command
 */
int execute(char *cmd, char *name, unsigned int line_no)
{
	char *args[64];
	char *full;
	pid_t pid;
	int status = 0, i = 0;

	full = find_path(cmd);
	if (full == NULL)
	{
		fprintf(stderr, "%s: %u: %s: not found\n", name, line_no, cmd);
		return (127);
	}
	args[0] = cmd;
	while (args[i] != NULL && i < 63)
		args[++i] = strtok(NULL, DELIM);
	args[i] = NULL;
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(full);
		return (1);
	}
	if (pid == 0)
	{
		execve(full, args, environ);
		fprintf(stderr, "%s: %u: %s: %s\n", name, line_no, cmd,
			errno == EACCES ? "Permission denied" : strerror(errno));
		free(full);
		_exit(126);
	}
	free(full);
	if (waitpid(pid, &status, 0) == -1)
	{
		perror(name);
		return (1);
	}
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (WEXITSTATUS(status));
}
