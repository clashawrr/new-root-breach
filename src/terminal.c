#include <stdio.h>
#include <string.h>

#define INPUT_SIZE   100
#define HISTORY_MAX  50
#define CLEAR_SCREEN "\033[2J\033[3J\033[H"

// Hooks provided by layer3.c
void layer3_enter(void);
int layer3_command(const char *cmd, const char *arg);
int layer3_file_count(void);
const char *layer3_file_name(int i);
const char *layer3_file_content(int i);

static char input[INPUT_SIZE];
static char cmd[32];
static char arg[64];
static char username[16] = "guest";

static char history[HISTORY_MAX][INPUT_SIZE];
static int history_count = 0;

static int trace = 0;
static int game_over = 0;
static int current_layer = 0;   // 0 = no layer entered yet

// Files shown before any layer is entered
static const char *default_names[2] = {"readme.txt", "notes.txt"};
static const char *default_content[2] = {
    "Vanguard Systems internal terminal.\nUnauthorized access is logged.",
    "TODO: rotate credentials. Someone keeps touching the logs."
};

// ---------- shared functions (used by layers too) ----------

void add_trace(int amount){
    trace += amount;
    if (trace >= 100){
        trace = 100;
        game_over = 1;
    }
}

int get_trace(void){
    return trace;
}

// ---------- helpers ----------

static void strip_newline(char *s){
    s[strcspn(s, "\n")] = '\0';
}

static void add_history(const char *line){
    if (history_count < HISTORY_MAX){
        strcpy(history[history_count], line);
        history_count++;
    } else {
        // full: drop the oldest entry, shift everything up
        for (int i = 1; i < HISTORY_MAX; i++){
            strcpy(history[i - 1], history[i]);
        }
        strcpy(history[HISTORY_MAX - 1], line);
    }
}

// File system: picks the default files or the current layer's files
static int file_count(void){
    if (current_layer == 3) return layer3_file_count();
    return 2;
}

static const char *file_name(int i){
    if (current_layer == 3) return layer3_file_name(i);
    return default_names[i];
}

static const char *file_content(int i){
    if (current_layer == 3) return layer3_file_content(i);
    return default_content[i];
}

// ---------- command handlers ----------

static void cmd_clear(void){
    printf(CLEAR_SCREEN);
    fflush(stdout);
}

static void cmd_ls(void){
    for (int i = 0; i < file_count(); i++){
        printf("%s\n", file_name(i));
    }
}

static void cmd_cat(void){
    if (arg[0] == '\0'){
        printf("cat: missing file operand\n");
        return;
    }
    for (int i = 0; i < file_count(); i++){
        if (strcmp(arg, file_name(i)) == 0){
            printf("%s\n", file_content(i));
            return;
        }
    }
    printf("cat: %s: No such file or directory\n", arg);
}

static void cmd_history(void){
    for (int i = 0; i < history_count; i++){
        printf("%4d  %s\n", i + 1, history[i]);
    }
}

static void cmd_status(void){
    printf("user:   %s\n", username);
    printf("host:   vanguard\n");
    if (current_layer == 0) printf("layer:  none\n");
    else printf("layer:  %d\n", current_layer);
    printf("trace:  %d%%\n", trace);
}

static void cmd_help(void){
    printf("available commands:\n");
    printf("GENERAL:\n");
    printf("  ls  cat  whoami  pwd  hostname  history  man  clear  exit\n");
    printf("ACCESS:\n");
    printf("  trace  status  connect\n\n");
    if (current_layer == 3){
        printf("layer commands:\n");
        printf("  decrypt  hint\n\n");
    }
    printf("type 'man <command>' for details of usage of command.\n\n");
}

static void cmd_man(void){
    if (arg[0] == '\0'){
        printf("What manual page do you want?\n");
    }
    else if (strcmp(arg, "ls") == 0){
        printf("ls - list files in the current directory\n");
    }
    else if (strcmp(arg, "cat") == 0){
        printf("cat <file> - shows the contents of a file\n");
    }
    else if (strcmp(arg, "whoami") == 0){
        printf("whoami - print the current user\n");
    }
    else if (strcmp(arg, "pwd") == 0){
        printf("pwd - print the current directory\n");
    }
    else if (strcmp(arg, "hostname") == 0){
        printf("hostname - print the name of this machine\n");
    }
    else if (strcmp(arg, "history") == 0){
        printf("history - list previously entered commands\n");
    }
    else if (strcmp(arg, "clear") == 0){
        printf("clear - clear the terminal screen\n");
    }
    else if (strcmp(arg, "trace") == 0){
        printf("trace - show how close VANGUARD is to locating you\n");
    }
    else if (strcmp(arg, "status") == 0){
        printf("status - show user, host, layer and trace level\n");
    }
    else if (strcmp(arg, "connect") == 0){
        printf("connect <n> - open a session on security layer n\n");
    }
    else if (strcmp(arg, "help") == 0){
        printf("help - list available commands\n");
    }
    else if (strcmp(arg, "man") == 0){
        printf("man <command> - show a short description of a command\n");
    }
    else if (strcmp(arg, "exit") == 0){
        printf("exit - close the session\n");
    }
    else if (current_layer == 3 && strcmp(arg, "decrypt") == 0){
        printf("decrypt <shift> - try to decrypt using the given shift\n");
    }
    else if (current_layer == 3 && strcmp(arg, "hint") == 0){
        printf("hint - ask for a nudge. each hint costs you.\n");
    }
    else {
        printf("No manual entry for %s\n", arg);
    }
}

static void cmd_connect(void){
    if (strcmp(arg, "3") == 0){
        current_layer = 3;
        strcpy(username, "admin");
        layer3_enter();
    }
    else if (arg[0] == '\0'){
        printf("usage: connect <layer>\n");
    }
    else {
        printf("connect: layer %s: no route to host\n", arg);
    }
}

// ---------- main loop ----------

void run_terminal(void){
    while (1){
        printf("%s@vanguard:~$ ", username);
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL){
            break;
        }

        strip_newline(input);

        cmd[0] = '\0';
        arg[0] = '\0';
        sscanf(input, "%31s %63s", cmd, arg);

        if (cmd[0] == '\0'){
            continue;
        }

        add_history(input);

        if (strcmp(cmd, "whoami") == 0){
            printf("%s\n", username);
        }
        else if (strcmp(cmd, "pwd") == 0){
            printf("/home/%s\n", username);
        }
        else if (strcmp(cmd, "hostname") == 0){
            printf("vanguard\n");
        }
        else if (strcmp(cmd, "ls") == 0){
            cmd_ls();
        }
        else if (strcmp(cmd, "cat") == 0){
            cmd_cat();
        }
        else if (strcmp(cmd, "clear") == 0){
            printf("warning: clear will clear the terminal, wiping everything printed in the terminal.\n");
            printf("type clear--no-preserve to override this failsafe.\n");
        }
        else if (strcmp(cmd, "clear--no-preserve")==0){
            cmd_clear();
        }
        else if (strcmp(cmd, "history") == 0){
            cmd_history();
        }
        else if (strcmp(cmd, "trace") == 0){
            printf("trace: %d%%\n", trace);
        }
        else if (strcmp(cmd, "status") == 0){
            cmd_status();
        }
        else if (strcmp(cmd, "help") == 0){
            cmd_help();
        }
        else if (strcmp(cmd, "man") == 0){
            cmd_man();
        }
        else if (strcmp(cmd, "connect") == 0){
            cmd_connect();
        }
        else if (strcmp(cmd, "layer3") == 0){
            // temporary command to enter layer 3
            current_layer = 3;
            strcpy(username, "admin");
            layer3_enter();
        }
        else if (strcmp(cmd, "exit") == 0){
            printf("session terminated.");
            break;
        }
        else if (current_layer == 3 && layer3_command(cmd, arg)){
            // layer 3 handled it (decrypt / hint)
        }
        else {
            printf("bash: %s: command not found\n", cmd);
        }

        if (game_over){
            printf("\n[!] your ip has been traced. count your days. connection terminated.\n");
            break;
        }
    }
    printf("\n");
}