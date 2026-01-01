/****************************************************************
 * Pappu Shell - Compatible with GCC 6.3.0
 * Works on older MinGW versions
 * 
 * Compile: gcc pappushell.c -o pappushell.exe -Wall
 * Run: .\pappushell.exe
 ****************************************************************/

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

/* Function prototypes */
void setup_console();
void print_banner();
void print_prompt();
char *read_input();
char **parse_input(char *input);
int execute_command(char **args);
int is_builtin_command(char **args);
void print_help();

/* Helper functions for new commands */
int parse_command(char *line, char *args[]);

/* Built-in commands */
int cmd_help(char **args);
int cmd_exit(char **args);
int cmd_clear(char **args);
int cmd_color(char **args);
int cmd_title(char **args);
int cmd_dir(char **args);
int cmd_cd(char **args);
int cmd_ping(char **args);  // Added ping command

/* Color definitions for older MinGW */
#ifndef FOREGROUND_CYAN
#define FOREGROUND_CYAN (FOREGROUND_BLUE | FOREGROUND_GREEN)
#endif

#ifndef FOREGROUND_YELLOW
#define FOREGROUND_YELLOW (FOREGROUND_RED | FOREGROUND_GREEN)
#endif

#ifndef FOREGROUND_MAGENTA
#define FOREGROUND_MAGENTA (FOREGROUND_RED | FOREGROUND_BLUE)
#endif

/* ========== MAIN FUNCTION ========== */
int main() {
    // Enable color support
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    
    // Setup console window
    setup_console();
    
    // Print banner
    print_banner();
    
    // Main shell loop
    char *input;
    char **args;
    
    while (1) {
        print_prompt();
        input = read_input();
        
        if (input == NULL || strlen(input) == 0) {
            free(input);
            continue;
        }
        
        args = parse_input(input);
        
        if (args[0] != NULL) {
            if (is_builtin_command(args)) {
                execute_command(args);
            } else {
                // Handle extended commands
                char *temp_args[MAX_ARGS];
                int argc = parse_command(input, temp_args);
                
                if (argc > 0) {
                    // Check for extended commands
                    if (strcmp(temp_args[0], "echo") == 0) {
                        for (int i = 1; i < argc; i++) {
                            printf("%s ", temp_args[i]);
                        }
                        printf("\n");
                    }
                    else if (strcmp(temp_args[0], "pwd") == 0) {
                        char cwd[256];
                        getcwd(cwd, sizeof(cwd));
                        printf("%s\n", cwd);
                    }
                    else if (strcmp(temp_args[0], "mkdir") == 0) {
                        if (argc > 1) {
                            char mkdir_cmd[300];
                            sprintf(mkdir_cmd, "mkdir %s", temp_args[1]);
                            system(mkdir_cmd);
                        }
                        else {
                            printf("Usage: mkdir <directory_name>\n");
                        }
                    }
                    else if (strcmp(temp_args[0], "rm") == 0 || strcmp(temp_args[0], "del") == 0) {
                        if (argc > 1) {
                            char del_cmd[300];
                            sprintf(del_cmd, "del %s", temp_args[1]);
                            system(del_cmd);
                        }
                        else {
                            printf("Usage: rm <file_name>\n");
                        }
                    }
                    else if (strcmp(temp_args[0], "type") == 0 || strcmp(temp_args[0], "cat") == 0) {
                        if (argc > 1) {
                            char cmd[300];
                            sprintf(cmd, "type %s", temp_args[1]);
                            system(cmd);
                        }
                        else {
                            printf("Usage: type <file_name>\n");
                        }
                    }
                    else if (strcmp(temp_args[0], "date") == 0) {
                        system("date /t");
                    }
                    else if (strcmp(temp_args[0], "time") == 0) {
                        system("time /t");
                    }
                    else if (strcmp(temp_args[0], "ver") == 0) {
                        printf("Pappu Shell v1.0 - Windows CLI\n");
                        system("ver");
                    }
                    else if (strcmp(temp_args[0], "copy") == 0) {
                        if (argc == 3) {
                            char copy_cmd[300];
                            sprintf(copy_cmd, "copy %s %s", temp_args[1], temp_args[2]);
                            system(copy_cmd);
                        }
                        else {
                            printf("Usage: copy <source> <destination>\n");
                        }
                    }
                    else if (strcmp(temp_args[0], "move") == 0) {
                        if (argc == 3) {
                            char move_cmd[300];
                            sprintf(move_cmd, "move %s %s", temp_args[1], temp_args[2]);
                            system(move_cmd);
                        }
                        else {
                            printf("Usage: move <source> <destination>\n");
                        }
                    }
                    else if (strcmp(temp_args[0], "ls") == 0) {
                        system("dir");
                    }
                    else {
                        // Execute as system command
                        system(input);
                    }
                } else {
                    system(input);
                }
            }
        }
        
        free(input);
        free(args);
    }
    
    return 0;
}

/* ========== SETUP CONSOLE WINDOW ========== */
void setup_console() {
    // Set console title
    SetConsoleTitle("Pappu Shell v1.0 - By Pappu Kumar Singh");
    
    // Get console handle
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // Set console size using system command (compatible way)
    system("mode con: cols=120 lines=40");
    
    // Set colors (like CMD: black background, light gray text)
    SetConsoleTextAttribute(hConsole, 
        FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    
    // Set cursor size
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = TRUE;
    cursorInfo.dwSize = 25;  // 25% size
    SetConsoleCursorInfo(hConsole, &cursorInfo);
    
    // Clear screen
    system("cls");
}

/* ========== PRINT BANNER ========== */
void print_banner() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // Save current color
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    WORD originalColor = csbi.wAttributes;
    
    // Draw top border
    SetConsoleTextAttribute(hConsole, 
        BACKGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    printf("==============================================================================\n");
    
    // Title with color
    SetConsoleTextAttribute(hConsole, 
        BACKGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("                        PAPPU SHELL v1.0                                      \n");
    
    // Subtitle
    SetConsoleTextAttribute(hConsole, 
        BACKGROUND_BLUE | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    printf("               Custom GUI Shell by Pappu Kumar Singh                          \n");
    
    // Bottom border
    printf("==============================================================================\n\n");
    
    // Reset to normal CMD colors
    SetConsoleTextAttribute(hConsole, originalColor);
    
    printf("Type 'help' for available commands\n");
    printf("Type 'exit' to quit\n\n");
}

/* ========== PRINT PROMPT ========== */
void print_prompt() {
    char cwd[MAX_INPUT];
    if (GetCurrentDirectory(MAX_INPUT, cwd) == 0) {
        strcpy(cwd, "C:\\");
    }
    
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // Save current color
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    WORD originalColor = csbi.wAttributes;
    
    // Prompt in green like CMD
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("%s", cwd);
    
    // Arrow in white
    SetConsoleTextAttribute(hConsole, originalColor);
    printf("> ");
}

/* ========== READ INPUT ========== */
char *read_input() {
    char *input = malloc(MAX_INPUT);
    if (!input) {
        printf("Memory error!\n");
        exit(1);
    }
    
    if (fgets(input, MAX_INPUT, stdin) == NULL) {
        free(input);
        return NULL;
    }
    
    // Remove newline
    input[strcspn(input, "\n")] = 0;
    
    return input;
}

/* ========== PARSE INPUT ========== */
char **parse_input(char *input) {
    char **args = malloc(MAX_ARGS * sizeof(char *));
    if (!args) {
        printf("Memory error!\n");
        exit(1);
    }
    
    int i = 0;
    char *token = strtok(input, " \t");
    
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i] = token;
        i++;
        token = strtok(NULL, " \t");
    }
    args[i] = NULL;
    
    return args;
}

/* ========== PARSE COMMAND ========== */
int parse_command(char *line, char *args[]) {
    int argc = 0;
    char *token = strtok(line, " \t");
    
    while (token != NULL && argc < MAX_ARGS - 1) {
        args[argc++] = token;
        token = strtok(NULL, " \t");
    }
    
    args[argc] = NULL;
    return argc;
}

/* ========== CHECK BUILT-IN COMMAND ========== */
int is_builtin_command(char **args) {
    if (args[0] == NULL) return 0;
    
    char cmd_lower[100];
    strcpy(cmd_lower, args[0]);
    for (int i = 0; cmd_lower[i]; i++) {
        cmd_lower[i] = tolower(cmd_lower[i]);
    }
    
    if (strcmp(cmd_lower, "help") == 0 ||
        strcmp(cmd_lower, "exit") == 0 ||
        strcmp(cmd_lower, "quit") == 0 ||
        strcmp(cmd_lower, "cls") == 0 ||
        strcmp(cmd_lower, "clear") == 0 ||
        strcmp(cmd_lower, "color") == 0 ||
        strcmp(cmd_lower, "title") == 0 ||
        strcmp(cmd_lower, "dir") == 0 ||
        strcmp(cmd_lower, "cd") == 0 ||
        strcmp(cmd_lower, "ping") == 0) {  // Ping added here
        return 1;
    }
    
    return 0;
}

/* ========== EXECUTE COMMAND ========== */
int execute_command(char **args) {
    if (args[0] == NULL) return 1;
    
    char cmd_lower[100];
    strcpy(cmd_lower, args[0]);
    for (int i = 0; cmd_lower[i]; i++) {
        cmd_lower[i] = tolower(cmd_lower[i]);
    }
    
    if (strcmp(cmd_lower, "help") == 0) return cmd_help(args);
    if (strcmp(cmd_lower, "exit") == 0 || strcmp(cmd_lower, "quit") == 0) return cmd_exit(args);
    if (strcmp(cmd_lower, "cls") == 0 || strcmp(cmd_lower, "clear") == 0) return cmd_clear(args);
    if (strcmp(cmd_lower, "color") == 0) return cmd_color(args);
    if (strcmp(cmd_lower, "title") == 0) return cmd_title(args);
    if (strcmp(cmd_lower, "dir") == 0) return cmd_dir(args);
    if (strcmp(cmd_lower, "cd") == 0) return cmd_cd(args);
    if (strcmp(cmd_lower, "ping") == 0) return cmd_ping(args);  // Ping handler added
    
    return 0;
}

/* ========== PRINT HELP ========== */
void print_help() {
    printf("\n=== PAPPU SHELL COMMANDS ===\n");
    printf("Basic Commands:\n");
    printf("  help           - Show this help message\n");
    printf("  exit/quit      - Exit the shell\n");
    printf("  cls/clear      - Clear screen\n");
    printf("  color <code>   - Change console colors\n");
    printf("  title <text>   - Change window title\n");
    
    printf("\nFile System Commands:\n");
    printf("  dir/ls         - List directory contents\n");
    printf("  cd <dir>       - Change directory\n");
    printf("  pwd            - Print working directory\n");
    printf("  mkdir <name>   - Create directory\n");
    printf("  rm/del <file>  - Delete file\n");
    printf("  type/cat <file>- Display file content\n");
    printf("  copy <src> <dst> - Copy file\n");
    printf("  move <src> <dst> - Move file\n");
    
    printf("\nUtility Commands:\n");
    printf("  echo <text>    - Print text\n");
    printf("  date           - Show current date\n");
    printf("  time           - Show current time\n");
    printf("  ver            - Show shell version\n");
    
    printf("\nSystem Commands:\n");
    printf("  Any Windows CMD command works too!\n");
    printf("====================================\n");
}

/* ========== BUILT-IN COMMANDS ========== */

/* HELP command */
int cmd_help(char **args) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // Save current color
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    WORD originalColor = csbi.wAttributes;
    
    // Cyan color
    SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("\n=================== PAPPU SHELL HELP ===================\n\n");
    
    // Green
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("BUILT-IN COMMANDS:\n");
    
    // White
    SetConsoleTextAttribute(hConsole, originalColor);
    printf("  help              Show this help message\n");
    printf("  cls, clear        Clear the screen\n");
    printf("  color <code>      Change text color (e.g., color 0A)\n");
    printf("  title <text>      Change window title\n");
    printf("  dir               List directory contents\n");
    printf("  cd <path>         Change directory\n");
    printf("  ping <host>       Ping a website (auto-adds -n 4)\n");  // Ping added to help
    printf("  exit, quit        Exit Pappu Shell\n\n");
    
    // Green
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("EXTENDED COMMANDS:\n");
    
    // White
    SetConsoleTextAttribute(hConsole, originalColor);
    printf("  echo <text>       Print text\n");
    printf("  pwd               Show current directory\n");
    printf("  mkdir <name>      Create directory\n");
    printf("  rm/del <file>     Delete file\n");
    printf("  type/cat <file>   View file content\n");
    printf("  date/time         Show date and time\n");
    printf("  ver               Show version\n");
    printf("  copy/move         Copy or move files\n");
    printf("  ls                Alias for 'dir' command\n\n");
    
    // Green
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("COLOR CODES (0-F):\n");
    
    // White
    SetConsoleTextAttribute(hConsole, originalColor);
    printf("  0:Black  1:Blue  2:Green  3:BlueGreen\n");
    printf("  4:Red    5:Pink  6:Yellow 7:White\n");
    printf("  8:Gray   9:Blue  A:Green  B:BlueGreen\n");
    printf("  C:Red    D:Pink  E:Yellow F:Bright White\n\n");
    
    // Cyan
    SetConsoleTextAttribute(hConsole, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("=====================================================\n\n");
    
    // Reset to original color
    SetConsoleTextAttribute(hConsole, originalColor);
    
    return 1;
}

/* PING command */
int cmd_ping(char **args) {
    // Count arguments
    int arg_count = 0;
    while (args[arg_count] != NULL) arg_count++;
    
    if (arg_count == 2) {
        // If ping has only hostname (e.g., "ping google.com"), add -n 4
        char ping_cmd[300];
        sprintf(ping_cmd, "ping %s -n 4", args[1]);
        system(ping_cmd);
    } else if (arg_count > 2) {
        // If ping has arguments (e.g., "ping google.com -n 2"), pass through
        char ping_cmd[300] = "ping";
        for (int i = 1; args[i] != NULL; i++) {
            strcat(ping_cmd, " ");
            strcat(ping_cmd, args[i]);
        }
        system(ping_cmd);
    } else {
        // Just "ping" without arguments - show help
        system("ping");
    }
    
    return 1;
}

/* EXIT command */
int cmd_exit(char **args) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // Save current color
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    WORD originalColor = csbi.wAttributes;
    
    // Yellow color for goodbye message
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    printf("\nThank you for using Pappu Shell!\n");
    printf("Created by Pappu Kumar Singh\n");
    
    // Reset color
    SetConsoleTextAttribute(hConsole, originalColor);
    
    exit(0);
    return 0;
}

/* CLEAR screen */
int cmd_clear(char **args) {
    system("cls");
    print_banner();  // Show banner again after clear
    return 1;
}

/* COLOR command */
int cmd_color(char **args) {
    if (args[1] == NULL) {
        printf("Usage: color <code>\n");
        printf("Example: color 0A (Black background, Green text)\n");
        return 1;
    }
    
    char command[20];
    snprintf(command, sizeof(command), "color %s", args[1]);
    system(command);
    return 1;
}

/* TITLE command */
int cmd_title(char **args) {
    if (args[1] == NULL) {
        printf("Usage: title <text>\n");
        return 1;
    }
    
    // Build title string
    char title[256] = "Pappu Shell - ";
    for (int i = 1; args[i] != NULL; i++) {
        if (i > 1) strcat(title, " ");
        strcat(title, args[i]);
    }
    
    SetConsoleTitle(title);
    return 1;
}

/* DIR command */
int cmd_dir(char **args) {
    char command[MAX_INPUT] = "dir";
    
    // Append arguments if any
    for (int i = 1; args[i] != NULL; i++) {
        strcat(command, " ");
        strcat(command, args[i]);
    }
    
    system(command);
    return 1;
}

/* CD command */
int cmd_cd(char **args) {
    if (args[1] == NULL) {
        printf("Usage: cd <directory>\n");
        return 1;
    }
    
    if (_chdir(args[1]) != 0) {
        printf("Cannot change to directory: %s\n", args[1]);
    }
    
    return 1;
}