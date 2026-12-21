# Simple Shell

A simple UNIX command line interpreter written in C.
It reads a command, runs it, and waits for the next one.

## Compilation

```sh
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Interactive mode:

```sh
$ ./hsh
($) ls -l
($) exit
```

Non-interactive mode:

```sh
$ echo "ls" | ./hsh
```
