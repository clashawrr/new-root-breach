#include <stdio.h>
#include <string.h>

#define INPUT_SIZE   100
#define HISTORY_MAX  50
#define CLEAR_SCREEN "\033[2J\033[3J\033[H"

// Links to the layers. Each takes the current trace, returns the trace on exit.
int run_layer1(int trace_in);
int run_layer2(int trace_in);
int run_new_layer3(int trace_in);

static char input[INPUT_SIZE];
static char cmd[32];
static char arg[64];
static char username[16] = "guest";

static char history[HISTORY_MAX][INPUT_SIZE];
static int history_count = 0;

static int trace = 0;

static const char *default_names[2] = {"readme.txt", "notes.txt"};
static const char *default_content[2] = {
    "Vanguard Systems internal terminal.\nUnauthorized access is logged.",
    "TODO: breach all layers starting from layer1 to reach root terminal."
};

// ---------- helpers ----------

static void strip_newline(char *s){
    s[strcspn(s, "\n")] = '\0';
}

static void add_history(const char *line){
    if (history_count < HISTORY_MAX){
        strcpy(history[history_count], line);
        history_count++;
    } else {
        for (int i = 1; i < HISTORY_MAX; i++){
            strcpy(history[i - 1], history[i]);
        }
        strcpy(history[HISTORY_MAX - 1], line);
    }
}

// ---------- command handlers ----------

static void cmd_clear(void){
    printf(CLEAR_SCREEN);
    fflush(stdout);
}

static void cmd_ls(void){
    for (int i = 0; i < 2; i++){
        printf("%s\n", default_names[i]);
    }
}

static void cmd_cat(void){
    if (arg[0] == '\0'){
        printf("cat: missing file operand\n");
        return;
    }
    for (int i = 0; i < 2; i++){
        if (strcmp(arg, default_names[i]) == 0){
            printf("%s\n", default_content[i]);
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
    printf("trace:  %d%%\n", trace);
}

static void cmd_help(void){
    printf("available commands:\n");
    printf("GENERAL:\n");
    printf("  ls  cat  whoami  pwd  hostname  history  man  clear  exit\n");
    printf("ACCESS:\n");
    printf("  trace  status layer1\n\n");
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
        printf("status - show user, host and trace level\n");
    }
    else if (strcmp(arg, "layer1") == 0){
        printf("layer1 - open a session on security layer 1\n");
    }
    else if (strcmp(arg, "layer3") == 0){
        printf("layer3 - open a session on security layer 3\n");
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
    else {
        printf("No manual entry for %s\n", arg);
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
        else if (strcmp(cmd, "clear--no-preserve") == 0){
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
        else if (strcmp(cmd, "layer1") == 0){
            trace = run_layer1(trace);
        }
        else if (strcmp(cmd, "layer3") == 0){
            // hand control to layer 3; get the trace back when it ends
            trace=run_new_layer3(trace);
        }
        else if (strcmp(cmd, "layer2")==0){
            trace=run_layer2(trace);
        }
        else if (strcmp(cmd, "exit") == 0){
            printf("session terminated.");
            break;
        }
        else {
            printf("bash: %s: command not found\n", cmd);
        }

        if (trace >= 100){
            printf("\n[!] your ip has been traced. count your days. connection terminated.\n");
            break;
        }
    }
    printf("\n");
}