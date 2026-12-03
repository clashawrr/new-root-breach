#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#define WRONG_GUESS_COST 10

// Provided by terminal.c
void add_trace(int amount);
int get_trace(void);

static int ready = 0;

static char names[4][16] = { // names of files ingame system
    "encryption.log", "security.log", "archive.log", "network.log"
};
static char logs[4][400];
static int hints_used = 0;

static char password[12] = "password";
static char encrypted[12];
static int shift;

static void encrypt(void){
    shift = rand() % 25 + 1;
    int i;
    for (i = 0; password[i] != '\0'; i++){
        int pos = password[i] - 'a' + 1;          // a=1, b=2 ... z=26
        int newpos = (pos + shift - 1) % 26 + 1;
        encrypted[i] = 'a' + newpos - 1;
    }
    encrypted[i] = '\0';
}
void layer3_enter(void){
    hints_used = 0;
    //for (int i = 0; i < 4; i++){
      //  snprintf(logs[i], sizeof(logs[i]), "[placeholder] contents of %s", names[i]);
    //}
    if (ready == 0){
        srand((unsigned int)time(NULL));
        encrypt();
        ready = 1;
    }
    
    printf("encrypted password: %s\n", encrypted);
    printf("[debug DELETE B4 release!] shift = %d\n", shift);   // delete before release
    printf("Something is protecting this system.\n\n");

    printf("A password has been scrambled:\n\n");

    printf("ENCRYPTED PASSWORD:\n");
    printf("%s\n\n", encrypted);

    printf("Encryption method: CAESAR CIPHER\n");
    printf("Shift key: UNKNOWN\n\n");

    printf("The original password is hidden somewhere\n");
    printf("in the system.\n\n");

    printf("Look through the available files and piece\n");
    printf("together the information they contain.\n\n");

    printf("GETTING STARTED\n\n");

    printf("  ls       - See which files are available\n");
    printf("  cat      - Open and read a file\n");
    printf("  decrypt  - Try a possible shift key\n");
    printf("  help     - See all available commands\n");
    printf("  hint     - Get a clue if you're stuck\n\n");

    printf("A Caesar cipher moves letters through the alphabet.\n");
    printf("Your task is to discover how many places they moved.\n\n");

    printf("Every incorrect shift increases the Trace Meter by 20%%.\n");
    printf("If it reaches 100%%, Vanguard terminates the session.\n\n");

    //printf("You have %d hints available.\n");
    printf("Hints do not increase the Trace Meter.\n\n");

    printf("Type 'help' for available commands.\n\n");
}

int layer3_file_count(void){
    return 4;
}

const char *layer3_file_name(int i){
    return names[i];
}

const char *layer3_file_content(int i){
    return logs[i];
}

// Returns 1 if it handled the command, 0 if not
int layer3_command(const char *cmd, const char *arg){
    if (strcmp(cmd, "decrypt") == 0){
        int guess;
        char attempt[12];

        if (sscanf(arg, "%d", &guess) != 1){
            printf("usage: decrypt <shift>\n");
            return 1;
        }
        if (guess < 1 || guess > 25){
            printf("decrypt: shift must be between 1 and 25\n");
            return 1;
        }

        int i;
        for (i = 0; encrypted[i] != '\0'; i++){
            int pos = encrypted[i] - 'a' + 1;
            int newpos = (pos - guess - 1 + 26) % 26 + 1;
            attempt[i] = 'a' + newpos - 1;
        }
        attempt[i] = '\0';

        if (strcmp(attempt, password) == 0){
            printf("decryption successful.\n");
            printf("password: %s\n", attempt);
            printf("use 'sudo -i' to enter root terminal.");
        } else {
            printf("decryption failed.\n");
            add_trace(10);
        }
        return 1;
    }
    if (strcmp(cmd, "hint") == 0){
        hints_used++;
        printf("[placeholder] hint #%d\n", hints_used);
        return 1;
    }
    return 0;
}