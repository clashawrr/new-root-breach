 #include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define WRONG_GUESS_COST 10
#define MAX_GUESSES 6           // guesses allowed before the vault locks
#define DEBUG_SHOW_NUMBER 1     // set to 0 before release
#define MAX_NUMBER 50
#define CLOSE_RANGE 3           // within this many = "close call"
#define FAR_RANGE 15            // this many or more away = "try harder"
#define GREEN "\033[1;32m"
#define RESET "\033[0m"
#define RED   "\033[1;31m"

// Provided by other files
int run_new_layer3(int trace_in);
void enable_red_ansi(void);     // defined in newlayer3.c
void spinforsec(int n);
void unisleep(int nms);

static int secret = 0;          // the number the player must guess
static int ready = 0;           // has the number been generated yet?
static int trace = 0;
static int hasSolved = 0;       // 1 once the player guesses correctly
static int guesses_used = 0;    // how many guesses have been used

#define HISTORY_MAX 50
static char history[HISTORY_MAX][100];   // commands typed so far
static int history_count = 0;

// saves a command in the history (drops the oldest when full)
static void add_history(const char *line) {
    if (history_count < HISTORY_MAX) {
        strcpy(history[history_count], line);
        history_count++;
    } else {
        for (int i = 1; i < HISTORY_MAX; i++) {
            strcpy(history[i - 1], history[i]);
        }
        strcpy(history[HISTORY_MAX - 1], line);
    }
}

// returns 1 if n is prime, 0 if not
static int is_prime(int n) {
    if (n < 2) return 0;
    for (int i = 2; i < n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

// returns 1 if n is a perfect square (has a whole-number root)
static int is_square(int n) {
    for (int i = 1; i * i <= n; i++) {
        if (i * i == n) return 1;
    }
    return 0;
}

// returns 1 if n is a perfect cube (1, 8, 27, 64...)
static int is_cube(int n) {
    for (int i = 1; i * i * i <= n; i++) {
        if (i * i * i == n) return 1;
    }
    return 0;
}

// returns the sum of the digits of n (e.g. 47 -> 11)
static int digit_sum(int n) {
    int sum = 0;
    while (n > 0) {
        sum = sum + n % 10;
        n = n / 10;
    }
    return sum;
}

// returns 1 if n reads the same backwards (7, 11, 22...)
static int is_palindrome(int n) {
    int reversed = 0;
    int temp = n;
    while (temp > 0) {
        reversed = reversed * 10 + temp % 10;
        temp = temp / 10;
    }
    return reversed == n;
}

// ends the game if trace has reached 100
static void check_game_over(void) {
    if (trace >= 100) {
        enable_red_ansi();
        printf("\n" RED);
        printf("============================================================\n");
        printf(" [ALERT] INTRUSION DETECTED\n");
        printf("============================================================\n");
        printf("VANGUARD has locked your terminal session.\n");
        fflush(stdout);
        unisleep(2000);

        printf("  > Uplink severed: layer2@vanguard terminated\n");
        fflush(stdout);
        unisleep(1000);

        printf("  > deploying countermeasures...");
        fflush(stdout);
        spinforsec(5);

        printf("\n");
        printf("your location has been traced.\n");
        printf("Count your days.\n");
        printf("============================================================\n");
        printf("                         GAME OVER\n");
        printf("============================================================\n");
        printf(RESET);
        fflush(stdout);
        exit(0);
    }
}

/* ---------- hints (one property of the secret number) ---------- */

#define PROPERTY_COUNT 9

static int order[PROPERTY_COUNT];   // the order the hints are given in (shuffled each launch)

// prints one fact about the secret number. p picks which fact (0..8)
static void print_property(int p) {
    if (p == 0) {
        if (secret <= MAX_NUMBER / 2) printf("hint: the number is in the range 1-%d\n", MAX_NUMBER / 2);
        else printf("hint: the number is in the range %d-%d\n", MAX_NUMBER / 2 + 1, MAX_NUMBER);
    }
    else if (p == 1) {
        if (secret % 2 == 0) printf("hint: the number is even\n");
        else printf("hint: the number is odd\n");
    }
    else if (p == 2) {
        if (is_prime(secret)) printf("hint: the number is prime\n");
        else printf("hint: the number is not prime\n");
    }
    else if (p == 3) {
        if (secret % 3 == 0) printf("hint: the number is divisible by 3\n");
        else printf("hint: the number is not divisible by 3\n");
    }
    else if (p == 4) {
        if (secret % 5 == 0) printf("hint: the number is divisible by 5\n");
        else printf("hint: the number is not divisible by 5\n");
    }
    else if (p == 5) {
        if (is_square(secret)) printf("hint: the number has a whole-number root\n");
        else printf("hint: the number has no whole-number root\n");
    }
    else if (p == 6) {
        if (is_cube(secret)) printf("hint: the number is a perfect cube\n");
        else printf("hint: the number is not a perfect cube\n");
    }
    else if (p == 7) {
        if (digit_sum(secret) > 6) printf("hint: the digit sum is greater than 6\n");
        else printf("hint: the digit sum is 6 or less\n");
    }
    else {
        if (is_palindrome(secret)) printf("hint: the number reads the same backwards\n");
        else printf("hint: the number does not read the same backwards\n");
    }
}

// puts 0..8 in a random order (so every launch gives hints in a different order)
static void shuffle_order(void) {
    for (int i = 0; i < PROPERTY_COUNT; i++) {
        order[i] = i;
    }
    for (int i = PROPERTY_COUNT - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }
}

/* ---------- guess ---------- */

static void do_guess(const char *arg) {
    int g;

    if (sscanf(arg, "%d", &g) != 1) {
        printf("usage: guess <number>\n");
        return;
    }
    if (g < 1 || g > MAX_NUMBER) {
        printf("guess: number must be between 1 and %d\n", MAX_NUMBER);
        return;
    }
    if (hasSolved) {
        printf("guess: layer 2 already breached. type 'layer3'.\n");
        return;
    }

    guesses_used++;

    if (g == secret) {
        printf(GREEN "access code accepted!" RESET "\n");
        hasSolved = 1;
        printf("security layer 2 breached. type 'layer3' to go deeper.\n");
        return;
    }

    int diff = (g > secret) ? (g - secret) : (secret - g);

    printf("access denied.\n");

    // higher / lower hint
    if (g < secret) printf("hint: go higher.\n");
    else            printf("hint: go lower.\n");

    // how far off the guess was
    if (diff <= CLOSE_RANGE)    printf("close call!\n");
    else if (diff >= FAR_RANGE) printf("try harder.\n");

    // a new fact about the number after every wrong attempt
    print_property(order[guesses_used - 1]);

    trace += WRONG_GUESS_COST;
    printf("guesses left: %d\n", MAX_GUESSES - guesses_used);

    // out of guesses: the vault locks and VANGUARD finishes the trace
    if (guesses_used >= MAX_GUESSES) {
        printf("vault locked. too many incorrect guesses.\n");
        trace = 100;
    }
    check_game_over();
}

/* ---------- entry point ---------- */

// Takes the current trace, returns it when the layer 2 session ends.
int run_layer2(int trace_in) {
    char input[100];
    char cmd[32];
    char arg[64];

    trace = trace_in;

    if (ready == 0) {
        srand((unsigned int)time(NULL));
        secret = (rand() % MAX_NUMBER) + 1;
        shuffle_order();
        ready = 1;
    }

    printf("type help for a list of commands\n\n");
    printf("layer 2: a vault is protected by a secret access code.\n");
    printf("the code is a whole number between 1 and %d.\n", MAX_NUMBER);
    printf("every wrong guess reveals a new fact about the number\n");
    printf("(prime, root, cube, even, divisible by 3...). use them to narrow it down.\n");
    printf("type 'guess <number>' to try a number.\n");
    printf("you have %d guesses. every wrong guess raises your trace\n", MAX_GUESSES);
    printf("and tells you higher or lower.\n\n");
#if DEBUG_SHOW_NUMBER
    printf("[DEBUG DELETE B4 release!] secret = %d\n", secret);
#endif

    while (trace < 100) {
        printf("layer2@vanguard:~$ ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        input[strcspn(input, "\n")] = '\0';

        cmd[0] = '\0';
        arg[0] = '\0';
        sscanf(input, "%31s %63s", cmd, arg);
        if (cmd[0] == '\0') {
            continue;
        }

        add_history(input);

        if (strcmp(cmd, "help") == 0) {
            printf("available commands:\n");
            printf("GENERAL:\n");
            printf("  ls  cat  whoami  pwd  hostname  history  man  clear  exit\n");
            printf("ACCESS:\n");
            printf("  trace  status  guess  layer2  layer3\n\n");
            printf("type 'man <command>' for details of usage of command.\n\n");
        }
        else if (strcmp(cmd, "ls") == 0) {
            printf("(empty)\n");
        }
        else if (strcmp(cmd, "cat") == 0) {
            if (arg[0] == '\0') printf("cat: missing file operand\n");
            else printf("cat: %s: No such file or directory\n", arg);
        }
        else if (strcmp(cmd, "guess") == 0) {
            do_guess(arg);
        }
        else if (strcmp(cmd, "layer2") == 0) {
            printf("layer2: already in layer2\n");
        }
        else if (strcmp(cmd, "history") == 0) {
            for (int i = 0; i < history_count; i++) {
                printf("%4d  %s\n", i + 1, history[i]);
            }
        }
        else if (strcmp(cmd, "layer3") == 0) {
            if (hasSolved == 0) {
                printf("layer3: permission denied. breach layer 2 first.\n");
                trace += WRONG_GUESS_COST;
                check_game_over();
            }
            else {
                trace = run_new_layer3(trace);
                break;      // leave layer 2 when layer 3 ends
            }
        }
        else if (strcmp(cmd, "exit") == 0) {
            printf("exiting layer2...\n");
            break;
        }
        else if (strcmp(cmd, "clear") == 0) {
            printf("warning: clear will clear the terminal, wiping everything printed in the terminal.\n");
            printf("type clear--no-preserve to override this failsafe.\n");
        }
        else if (strcmp(cmd, "clear--no-preserve") == 0) {
            printf("\033[2J\033[3J\033[H");
        }
        else if (strcmp(cmd, "whoami") == 0) {
            printf("layer2\n");
        }
        else if (strcmp(cmd, "pwd") == 0) {
            printf("/home/layer2\n");
        }
        else if (strcmp(cmd, "hostname") == 0) {
            printf("vanguard\n");
        }
        else if (strcmp(cmd, "trace") == 0) {
            printf("trace: %d%%\n", trace);
        }
        else if (strcmp(cmd, "status") == 0) {
            if (hasSolved) printf("status: layer 2 breached\n");
            else printf("status: secure, guesses left: %d\n", MAX_GUESSES - guesses_used);
        }
        else if (strcmp(cmd, "man") == 0) {
            if (arg[0] == '\0') printf("man: usage: man <command>\n");
            else if (strcmp(arg, "ls") == 0) {
                printf("ls: usage: ls\n");
                printf("lists all files in the current directory.\n");
            }
            else if (strcmp(arg, "cat") == 0) {
                printf("cat: usage: cat <filename>\n");
                printf("displays the contents of the specified file.\n");
            }
            else if (strcmp(arg, "whoami") == 0) {
                printf("whoami: usage: whoami\n");
                printf("displays the current username.\n");
            }
            else if (strcmp(arg, "pwd") == 0) {
                printf("pwd: usage: pwd\n");
                printf("displays the current working directory.\n");
            }
            else if (strcmp(arg, "hostname") == 0) {
                printf("hostname: usage: hostname\n");
                printf("displays the hostname of the system.\n");
            }
            else if (strcmp(arg, "clear") == 0) {
                printf("clear: usage: clear\n");
                printf("clears the terminal screen only if used with the flag --no-preserve.\n");
            }
            else if (strcmp(arg, "trace") == 0) {
                printf("trace: usage: trace\n");
                printf("displays the current trace percentage.\n");
            }
            else if (strcmp(arg, "status") == 0) {
                printf("status: usage: status\n");
                printf("displays the current security status.\n");
            }
            else if (strcmp(arg, "guess") == 0) {
                printf("guess: usage: guess <number>\n");
                printf("tries a number as the access code. you only get a limited number of guesses.\n");
                printf("a wrong guess raises your trace\n");
                printf("and tells you higher/lower, plus 'close call' or 'try harder'.\n");
            }
            else if (strcmp(arg, "history") == 0) {
                printf("history: usage: history\n");
                printf("lists the commands entered so far.\n");
            }
            else if (strcmp(arg, "layer2") == 0) {
                printf("layer2: usage: layer2\n");
                printf("you are already in layer 2.\n");
            }
            else if (strcmp(arg, "layer3") == 0) {
                printf("layer3: usage: layer3\n");
                printf("opens a layer 3 session. requires layer 2 to be breached.\n");
            }
            else if (strcmp(arg, "exit") == 0) {
                printf("exit: usage: exit\n");
                printf("exits the current layer or session.\n");
            }
            else if (strcmp(arg, "man") == 0) {
                printf("man: usage: man <command>\n");
                printf("displays the manual for the specified command.\n");
            }
            else if (strcmp(arg, "clear--no-preserve") == 0) {
                printf("clear--no-preserve: usage: clear--no-preserve\n");
                printf("clears the terminal screen without preserving any output.\n");
            }
            else printf("No manual entry for %s\n", arg);
        }
        else {
            printf("bash: %s: command not found\n", cmd);
        }
    }

    return trace;   // hand the trace back to the main terminal
}
