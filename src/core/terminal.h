#ifndef TERMINAL
#define TERMINAL

#include "main.h"

typedef struct TerminalCommand {
    char* name;
    void (*command)(uint32_t, char**);
    struct TerminalCommand* next;

} TerminalCommand;

void run_terminal();
void add_terminal_command(TerminalCommand* terminalCommand);
//void add_terminal_command(char* name, void (*command)(uint32_t, char**));

#endif