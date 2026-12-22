#include "shell.h"

/**
 * _getenv - gets the value of an environment variable
 * @name: the variable name
 *
 * Return: pointer to the value, or NULL if not found
 */
char *_getenv(const char *name)
{
	int i = 0;
	size_t len = strlen(name);

	while (environ[i] != NULL)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
		i++;
	}
	return (NULL);
}

/**
 * build_path - joins a directory and a command with a '/'
 * @dir: the directory
 * @cmd: the command
 *
 * Return: newly allocated full path, or NULL on failure
 */
char *build_path(const char *dir, const char *cmd)
{
	char *full;
	size_t dlen = strlen(dir), clen = strlen(cmd);

	if (dlen == 0)
	{
		dir = ".";
		dlen = 1;
	}
	full = malloc(dlen + clen + 2);
	if (full == NULL)
		return (NULL);
	strcpy(full, dir);
	full[dlen] = '/';
	strcpy(full + dlen + 1, cmd);
	return (full);
}

/**
 * find_path - finds the full path of a command
 * @cmd: the command name
 *
 * Return: newly allocated full path, or NULL if not found
 */
char *find_path(char *cmd)
{
	char *path, *copy, *dir, *full, *sep;

	if (cmd == NULL)
		return (NULL);
	if (strchr(cmd, '/') != NULL)
	{
		if (access(cmd, F_OK) == 0)
			return (strdup(cmd));
		return (NULL);
	}
	path = _getenv("PATH");
	if (path == NULL || *path == '\0')
		return (NULL);
	copy = strdup(path);
	if (copy == NULL)
		return (NULL);
	dir = copy;
	while (dir != NULL)
	{
		sep = strchr(dir, ':');
		if (sep != NULL)
			*sep = '\0';
		full = build_path(dir, cmd);
		if (full != NULL && access(full, F_OK) == 0)
		{
			free(copy);
			return (full);
		}
		free(full);
		dir = (sep != NULL) ? sep + 1 : NULL;
	}
	free(copy);
	return (NULL);
}
