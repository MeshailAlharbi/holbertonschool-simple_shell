#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PROMPT "($) "
#define DELIM " \t\r\n"

extern char **environ;

int execute(char *cmd, char *name, unsigned int line_no);
char *_getenv(const char *name);
char *build_path(const char *dir, const char *cmd);
char *find_path(char *cmd);
int print_env(void);

#endif /* SHELL_H */
