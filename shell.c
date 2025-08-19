#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <process.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64

void parse_command(char *cmd, char **args) {
    int i = 0;
    char *token = strtok(cmd, " \t\n");
    
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL;
}

int execute_command(char **args) {
    if (args[0] == NULL) return 1;
    
    // Comandos internos
    if (strcmp(args[0], "exit") == 0) {
        return 0;
    }
    
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            SetCurrentDirectory(getenv("USERPROFILE"));
        } else {
            if (!SetCurrentDirectory(args[1])) {
                printf("cd: No se puede cambiar al directorio\n");
            }
        }
        return 1;
    }
    
    // Ejecutar comando externo
    char cmd_line[MAX_CMD_LEN] = "";
    for (int i = 0; args[i] != NULL; i++) {
        if (i > 0) strcat(cmd_line, " ");
        strcat(cmd_line, args[i]);
    }
    
    int result = system(cmd_line);
    if (result == -1) {
        printf("Error ejecutando comando\n");
    }
    
    return 1;
}

int main() {
    char command[MAX_CMD_LEN];
    char *args[MAX_ARGS];
    int status = 1;
    
    printf("Shell simple - Escribe 'exit' para salir\n");
    
    while (status) {
        printf("shell> ");
        fflush(stdout);
        
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }
        
        parse_command(command, args);
        status = execute_command(args);
    }
    
    return 0;
}