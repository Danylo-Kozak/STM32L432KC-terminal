#include "terminal.h"

#define MAX_INPUT_LENGTH 512
#define MAX_TOKEN_LENGTH 64

void execute_command(char* command, uint32_t argc, char** args);
void echo(uint32_t argc, char** args);

TerminalCommand echoCommand = {
    "echo",
    echo,
    NULL
};

void run_terminal() {
    char ch;
    char fullCommand[MAX_INPUT_LENGTH];
    uint32_t i = 0;
    ch = getchar();
    if(ch == EOF) return;
    while (ch != '\n' && ch != EOF && i < MAX_INPUT_LENGTH)
    {
        fullCommand[i] = ch;
        ch = getchar();
        i++;
    }
    fullCommand[i] = '\0';

    //User input split into strings
    char* splitCommand[MAX_TOKEN_LENGTH];
    
    //Number of strings minus the first string containing command name
    uint32_t argsCount;
    argsCount = split_string(splitCommand, fullCommand) - 1;

    //First string is command name, other strings are command arguments
    execute_command(splitCommand[0], argsCount, splitCommand + 1);
}

//Finds and executes a command that matches given name
void execute_command(char* commandName, uint32_t argc, char** args) {
    //Echo command acts as head for commands list
    TerminalCommand *currentCommand = &echoCommand;
    
    //Look for command with same name
    while(strcmp((*currentCommand).name, commandName) != 0) {
        if((*currentCommand).next == NULL) {
            return;
        }
        currentCommand = (*currentCommand).next;
    }
    (*currentCommand).command(argc, args);
}

//Adds new command to the list of commands
void add_terminal_command(TerminalCommand* terminalCommand) {
    //Echo command acts as head for commands list
    TerminalCommand* currentCommand = &echoCommand;
    
    //Iterate commands list until tail is reached
    while((*currentCommand).next != NULL) {
        currentCommand = (*currentCommand).next;
    }
    (*currentCommand).next = terminalCommand;
}

//Prints all arguments in succession
void echo(uint32_t argc, char** args) {
    if(argc == 0) return;
    printf(args[0]);
    uint32_t i = 1;
    while(i < argc) {
        printf(" ");
        printf(args[i]);
        i++;
    }   
    printf("\r\n");
}

