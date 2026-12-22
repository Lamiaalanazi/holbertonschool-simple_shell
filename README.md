# Simple Shell

A simple UNIX command line interpreter written in C, based on the behavior of `/bin/sh`.

## Features

- Interactive mode (with a prompt) and non-interactive mode
- Commands with arguments
- Command search in `PATH`; `fork` is not called if the command does not exist
- Built-ins: `exit` and `env`
- End-of-file (`Ctrl+D`) handling
- Error messages in the same format as `sh`

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Interactive mode:

```
$ ./hsh
($) /bin/ls
AUTHORS  README.md  builtins.c  execute.c  hsh  main.c
($) exit
$
```

Non-interactive mode:

```
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

## How it works

1. Display the prompt if the input is a terminal
2. Read a line with `getline`
3. Split it into words with `strtok`
4. Run it directly if it is a built-in
5. Otherwise find the program, using `PATH` if needed
6. Create a child process with `fork` and run the program with `execve`
7. Wait for the child with `waitpid`, then start again

## Files

| File | Description |
| --- | --- |
| `shell.h` | Includes, shell structure and prototypes |
| `main.c` | Main loop |
| `parser.c` | Splits a line into words |
| `path.c` | Finds commands and reads environment variables |
| `execute.c` | Runs commands and prints errors |
| `builtins.c` | `exit` and `env` |
| `man_1_simple_shell` | Manual page, open it with `man ./man_1_simple_shell` |

## Limitations

Pipes, redirections, semicolons, quotes, variables and wildcards are not supported.

## Authors

See the [AUTHORS](AUTHORS) file.
