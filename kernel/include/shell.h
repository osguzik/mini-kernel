#ifndef SHELL_H
#define SHELL_H

// Executes a command line in place.
// The buffer must be writable and null-terminated.
// The original contents are modified during parsing.
void shell_exec(char *line);

#endif // !SHELL_H