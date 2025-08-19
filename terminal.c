#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_CMD 1024
#define MAX_ARGS 64
#define MAX_OUTPUT 8192

void clear_screen() {
    system("cls");
}

void show_help() {
    printf("Comandos disponibles:\n");
    printf("  help     - Mostrar esta ayuda\n");
    printf("  clear    - Limpiar pantalla\n");
    printf("  cd <dir> - Cambiar directorio\n");
    printf("  pwd      - Mostrar directorio actual\n");
    printf("  exit     - Salir\n");
    printf("  Cualquier comando de Windows (dir, type, etc.)\n\n");
}

void get_current_dir() {
    char cwd[MAX_PATH];
    GetCurrentDirectory(MAX_PATH, cwd);
    printf("%s", cwd);
}

void parse_command(char *input, char **args) {
    int i = 0;
    char *token = strtok(input, " \t\n");
    
    while (token && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL;
}

int execute_builtin(char **args) {
    if (!args[0]) return 1;
    
    if (strcmp(args[0], "exit") == 0) {
        return 0;
    }
    
    if (strcmp(args[0], "help") == 0) {
        show_help();
        return 1;
    }
    
    if (strcmp(args[0], "clear") == 0) {
        clear_screen();
        return 1;
    }
    
    if (strcmp(args[0], "pwd") == 0) {
        get_current_dir();
        printf("\n");
        return 1;
    }
    
    if (strcmp(args[0], "cd") == 0) {
        if (args[1]) {
            if (!SetCurrentDirectory(args[1])) {
                printf("cd: No se puede acceder a '%s'\n", args[1]);
            }
        } else {
            SetCurrentDirectory(getenv("USERPROFILE"));
        }
        return 1;
    }
    
    return -1; // No es comando interno
}

void execute_external(char **args) {
    char command[MAX_CMD] = "";
    
    // Construir comando completo
    for (int i = 0; args[i]; i++) {
        if (i > 0) strcat(command, " ");
        strcat(command, args[i]);
    }
    
    // Ejecutar y mostrar salida
    FILE *fp = _popen(command, "r");
    if (fp) {
        char buffer[256];
        while (fgets(buffer, sizeof(buffer), fp)) {
            printf("%s", buffer);
        }
        _pclose(fp);
    } else {
        printf("Error: No se pudo ejecutar '%s'\n", command);
    }
}

void show_prompt() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("shell:");
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    get_current_dir();
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    printf("$ ");
}

int main() {
    char input[MAX_CMD];
    char *args[MAX_ARGS];
    int running = 1;
    
    // Configurar consola
    SetConsoleTitle("Terminal C - Shell Personalizada");
    
    printf("=== TERMINAL C ===\n");
    printf("Escribe 'help' para ver comandos disponibles\n\n");
    
    while (running) {
        show_prompt();
        
        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }
        
        // Remover salto de línea
        input[strcspn(input, "\n")] = 0;
        
        if (strlen(input) == 0) continue;
        
        parse_command(input, args);
        
        int builtin_result = execute_builtin(args);
        if (builtin_result == 0) {
            running = 0; // exit
        } else if (builtin_result == -1) {
            execute_external(args); // comando externo
        }
        // Si builtin_result == 1, ya se ejecutó comando interno
    }
    
    printf("Saliendo de la terminal...\n");
    return 0;
}