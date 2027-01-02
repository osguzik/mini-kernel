#include "shell.h"
#include "console.h"
#include "string.h"

#include <stdbool.h>
#include <stddef.h>

#define SHELL_MAX_ARGS 64 // Includes the command name.

static int shell_split(char *line, char **argv) {
    int argc = 0;
    bool in_word = false;

    for (char *p = line; *p != '\0'; p++) {
        if (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') {
            *p = '\0';
            in_word = false;
        } else if (!in_word) {
            if (argc == SHELL_MAX_ARGS) {
                return -1;
            }

            argv[argc++] = p;
            in_word = true;
        }
    }

    argv[argc] = NULL;
    return argc;
}

static void print_help(void) {
    console_puts("help  - List commands\n");
    console_puts("clear - Clear the screen\n");
}

static void print_unknown_command(const char *arg0) {
    console_puts("Unknown command: ");
    console_puts(arg0);
    console_putc('\n');
}

void shell_exec(char *line) {
    char *argv[SHELL_MAX_ARGS + 1];

    int argc = shell_split(line, argv);
    if (argc < 0) {
        console_puts("Error: too many arguments\n");
        return;
    }

    if (argc == 0) {
        return;
    }

    if (strcmp(argv[0], "help") == 0) {
        print_help();
    } else if (strcmp(argv[0], "clear") == 0) {
        console_clear();
    } else {
        print_unknown_command(argv[0]);
    }
}