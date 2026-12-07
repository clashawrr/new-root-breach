#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// colours
#define GREEN "\033[1;32m"
#define RED   "\033[1;31m"
#define CYAN  "\033[1;36m"
#define RESET "\033[0m"

// functions that live in other files
int read_command(char cmd[], char arg[]);
int common_command(const char cmd[], int trace);
void game_over_if_traced(int trace, const char layer[]);
int run_layer2(int trace_in);
void checking_animation(int style);
void story_intro(void);



// global variables (every function below can use them)
char first[10];       // first half of the word, like "sha"
char second[10];
char mid[5];         // middle part of the word, like "dow"
char symbol;         // special symbol: @ or # or $
int number;          // two digit number, like 56
char password[20];   // full password, like shadow56
int pos1;            // line where clue 1 is hidden
int pos2;            // line where clue 2 is hidden
int variant;         // which wording of the clues is used (0, 1 or 2)
int ready = 0;       // 0 = puzzle not made yet, 1 = made
int intro_shown = 0;   // 0 = story not shown yet, 1 = already shown

// STEP 1: make the puzzle (runs only once)
void make_puzzle(void) {
    int w;

    srand(time(NULL));      // new random numbers every time the game starts
    w = rand() % 12;         // random number from 0 to 11

    // pick a word by splitting it into two halves
    if (w == 0) { strcpy(first, "for"); strcpy(mid, "bid"); strcpy(second, "den"); }
    else if (w == 1) { strcpy(first, "vir"); strcpy(mid, "u"); strcpy(second, "ses"); }
    else if (w == 2) { strcpy(first, "ter"); strcpy(mid, "mi"); strcpy(second, "nal"); }
    else if (w == 3) { strcpy(first, "sec"); strcpy(mid, "r"); strcpy(second, "ets"); }
    else if (w == 4) { strcpy(first, "tra"); strcpy(mid, "ck"); strcpy(second, "ing"); }
    else if (w == 5) { strcpy(first, "aut"); strcpy(mid, "hor"); strcpy(second, "ize"); }
    else if (w == 6) { strcpy(first, "dig"); strcpy(mid, "i"); strcpy(second, "tal"); }
    else if (w == 7) { strcpy(first, "sec"); strcpy(mid, "ur"); strcpy(second, "ity"); }
    else if (w == 8) { strcpy(first, "ano"); strcpy(mid, "nym"); strcpy(second, "ous"); }
    else if (w == 9) { strcpy(first, "alg"); strcpy(mid, "ori"); strcpy(second, "thm"); }
    else if (w == 10) { strcpy(first, "bla"); strcpy(mid, "ckl"); strcpy(second, "ist"); }
    else { strcpy(first, "pha"); strcpy(mid, "n"); strcpy(second, "tom"); }
    // pick a symbol
    w = rand() % 3;
    if (w == 0) symbol = '@';
    else if (w == 1) symbol = '#';
    else symbol = '$';

    number = 10 + rand() % 90;      // 10 to 99
    variant = rand() % 3;           // 0, 1 or 2
    pos1 = 1 + rand() % 3;          // clue 1 on line 1, 2 or 3
    pos2 = 5 + rand() % 3;          // clue 2 on line 5, 6 or 7

    // join first + second + symbol + number into the password
    // %c is the blank for ONE character
    sprintf(password, "%s%s%s%c%d", first, mid, second, symbol, number);
}


// STEP 2: a useless line (this is the "noise")
void print_noise(void) {
    int r = rand() % 12;

    if (r == 0) printf("cron: cleanup job finished\n");
    else if (r == 1) printf("sshd: connection closed by 10.0.4.17\n");
    else if (r == 2) printf("disk: usage at 61%%\n");
    else if (r == 3) printf("firewall: 3 packets dropped\n");
    else if (r == 4) printf("usb: new device detected\n");
    else if (r == 5) printf("network: link is up\n");
    else if (r == 6) printf("mail: queue is empty\n");
    else if (r == 7) printf("printer: out of paper\n");
    else if (r == 8) printf("ntp: clock synchronised\n");
    else if (r == 9) printf("update: no new packages\n");
    else if (r == 10) printf("kernel: temperature normal\n");
    else printf("audit: session opened for guest\n");
}


// STEP 3: a real clue
// which = which log file (0, 1, 2)    slot = clue 1 or clue 2
void print_clue(int which, int slot)
 {
    if (which == 0 && slot == 1)
     {
        if (variant == 0) printf("admin: reminder, my password's starting 3 letters are '%s'\n", first);
        else if (variant == 1) printf("vault: first 3 letters are saved as '%s'\n", first);
        else printf("helpdesk: user said the password's first 3 letters are '%s'\n", first);
    }
    else if (which == 0 && slot == 2) 
    {
       printf("policy: the password is a single word\n");
    }
    else if (which == 1 && slot == 1)
     {
        if (variant == 0) printf("admin: my password last 3 letters are '%s'\n", second);
        else if (variant == 1) printf("vault: last 3 letters are saved as '%s'\n", second);
        else printf("helpdesk: user said the password's last 3 letters are '%s'\n", second);
    }
    else if (which == 1 && slot == 2)
     {
        printf("policy: Decode the missing middle letters to reveal the secret password.\n");
    }
    else if (which == 2 && slot == 1) 
    {
        if (variant == 0) printf("backup: first digit of the number is %d\n", number / 10);
        else if (variant == 1) printf("backup: the number begins with %d\n", number / 10);
        else printf("backup: tens digit stored as %d\n", number / 10);
    }
    else if (which == 2 && slot == 2) 
    {
        if (variant == 0) printf("backup: last digit of the number is %d\n", number % 10);
        else if (variant == 1) printf("backup: the number ends with %d\n", number % 10);
        else printf("backup: units digit stored as %d\n", number % 10);
    }
    else if (which == 3 && slot == 1)
     {
        if (variant == 0) printf("security: the password contains the symbol '%c'\n", symbol);
        else if (variant == 1) printf("vault: special character stored is '%c'\n", symbol);
        else printf("helpdesk: user said the symbol is '%c'\n", symbol);
    }
    else 
    {
         printf("policy: a password is a word, then a symbol, then a number without spaces.\n");
    }
}

// STEP 4: print a whole log file (9 lines)
void print_log(int which)
 {
    int i;

    // i starts at 0, runs while i < 9, and goes up by 1 each time
    for (i = 0; i < 9; i++) {
        printf("[09:%02d] ", 10 + i * 3);     // fake time

        if (i == pos1) print_clue(which, 1);        // clue 1 goes here
        else if (i == pos2) print_clue(which, 2);   // clue 2 goes here
        else print_noise();                         // all other lines are noise
    }
}
// STEP 5: welcome message
void print_intro(void) 
{
    printf(CYAN "\n=== VANGUARD : LAYER 1 - LOG INVESTIGATION ===\n" RESET);
    printf("Welcome, guest. An admin left traces of a password in four logs.\n");
    printf("Your mission is to find it.\n\n");
    printf("Step 1: type 'ls' to see the log files.\n");
    printf("Step 2: type 'cat <file>' to open each one.\n");
    printf("Step 3: look for lines about passwords or numbers.\n");
    printf(" Read carefully.Not every line is meant to help you.\n");
    printf("Step 4: join the clues together.\n");
    printf("Step 5: type 'password <your answer>'.\n\n");
    printf("Type 'help' for commands,  'exit' to leave.\n\n");
}

// STEP 6: the main function of layer 1
// loading animation choice: 0 = spinning bar, 1 = progress bar

#define ANIMATION_STYLE 2
int run_layer1(int trace_in)
 {
    char cmd[32];
    char arg[64];
    int trace = trace_in;
    int seen0 = 0, seen1 = 0, seen2 = 0, seen3 = 0;    // 1 once that log is opened
   

    if (ready == 0) 
    {
        make_puzzle();
        ready = 1;
    }
     if (intro_shown == 0) {
        story_intro();
        intro_shown = 1;
    }
    print_intro();

    while (1)
     {
        if (read_command(cmd, arg) == 0) break;     // input ended
        if (cmd[0] == '\0') continue;               // empty line, ask again
        if (common_command(cmd, trace) == 1) continue;   // whoami, pwd... done

        if (strcmp(cmd, "help") == 0) {
            printf("ls  cat  password  trace  whoami  pwd  hostname  clear  exit\n");
        }
        else if (strcmp(cmd, "ls") == 0) {
            printf("auth.log\nsystem.log\nbackup.log\nrules.log\n");
        }
        else if (strcmp(cmd, "cat") == 0) {
            if (strcmp(arg, "auth.log") == 0) {
                print_log(0);
                seen0 = 1;
            }
            else if (strcmp(arg, "system.log") == 0) {
                print_log(1);
                seen1 = 1;
            }
            else if (strcmp(arg, "backup.log") == 0) {
                print_log(2);
                seen2 = 1;
            }
            else if (strcmp(arg, "rules.log") == 0) {
                print_log(3);
                seen3 = 1;
            }
            else {
                printf("cat: %s: No such file\n", arg);
            }
        }
       
        else if (strcmp(cmd, "password") == 0) 
        {
            
              if (strcmp(arg, password) == 0)
              {   
                checking_animation(ANIMATION_STYLE);
                printf(GREEN "ACCESS GRANTED. Layer 1 complete.\n" RESET);
                return run_layer2(trace);       // go to layer 2
              }
            else
             {
                checking_animation(ANIMATION_STYLE);
                trace = trace + 10;              // wrong answer: trace goes up
                printf(RED "ACCESS DENIED." RESET " trace: %d%%\n", trace);
                game_over_if_traced(trace, "layer1");
                printf("hint: Password also includes numbers,special characters and a meaningful word.\n");
            }
        }
        else if (strcmp(cmd, "exit") == 0) 
        {
            break;
        }
        else {
            printf("bash: %s: command not found\n", cmd);
        }
    }
    return trace;
}
