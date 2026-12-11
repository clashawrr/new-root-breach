#define _POSIX_C_SOURCE 200809L   // needed so nanosleep works on Mac and Linux

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define RED_ON  "\033[1;31m"   // turn text red
#define RED_OFF "\033[0m"      // back to normal colour

void unisleep(int nms);
/* Commands that every layer shares. No other file needs to repeat them. */

// Prints the prompt, reads a line, splits it. Returns 0 on end of input.
int read_command(char cmd[], char arg[]) {
    char input[100];

    printf("\033[1;32mguest@vanguard\033[0m:~$ ");
    fflush(stdout);
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("\n");
        return 0;
    }
    cmd[0] = '\0';
    arg[0] = '\0';
    sscanf(input, "%31s %63s", cmd, arg);   // cmd[32], arg[64]
    return 1;
}

// Returns 1 if the command was handled here, 0 if not
int common_command(const char cmd[], int trace) {
    if (strcmp(cmd, "whoami") == 0)        printf("guest\n");
    else if (strcmp(cmd, "pwd") == 0)      printf("/home/guest\n");
    else if (strcmp(cmd, "hostname") == 0) printf("vanguard\n");
    else if (strcmp(cmd, "trace") == 0)    printf("trace: %d%%\n", trace);
    else if (strcmp(cmd, "clear") == 0)    printf("\033[2J\033[3J\033[H");
    else return 0;
    return 1;
}



// Waits for some milliseconds. Windows uses Sleep, Mac and Linux use nanosleep.
void wait_ms(int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    struct timespec t;
    t.tv_sec = ms / 1000;
    t.tv_nsec = (ms % 1000) * 1000000L;
    nanosleep(&t, NULL);
#endif
}

// Makes the Windows console show colours and the ■ □ symbols properly.
// On Mac and Linux this does nothing.
static void setup_console(void) {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    SetConsoleOutputCP(CP_UTF8);                 // allow ■ and □
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | 0x0004);        // allow colour codes
    }
#endif
}

// Loading animation shown while a password is being checked.
// style 0 = spinner that turns round and round
// style 1 = progress bar  [#####-----] 50%
// style 2 = LOADING... with a bar of boxes  ■■■■■□□□□□
// style 3 = a bar with the word LOADING inside that fills up
void checking_animation(int style) {
    char frames[4] = {'|', '/', '-', '\\'};
    char text[] = "      LOADING       ";      // exactly 20 characters
    int i, j;

    setup_console();

    if (style == 0) {
        for (i = 0; i < 20; i++) {
            printf("\rverifying password... %c", frames[i % 4]);
            fflush(stdout);        // show it right now, do not wait for a new line
            wait_ms(100);
        }
    }
    else if (style == 1) {
        for (i = 0; i <= 20; i++) {
            printf("\rverifying password [");
            for (j = 0; j < 20; j++) {
                if (j < i) printf("#");
                else printf("-");
            }
            printf("] %3d%%", i * 5);
            fflush(stdout);
            wait_ms(100);
        }
    }
    else if (style == 2) {
        printf("LOADING...\n");
        for (i = 0; i <= 20; i++) {
            printf("\r");
            for (j = 0; j < 20; j++) {
                if (j < i) printf("\xe2\x96\xa0");      // ■ filled box
                else printf("\xe2\x96\xa1");           // □ empty box
            }
            printf(" %3d%%", i * 5);
            fflush(stdout);
            wait_ms(100);
        }
        printf("\n");
    }
    else {
        for (i = 0; i <= 20; i++) {
            printf("\r[");
            for (j = 0; j < 20; j++) {
                if (j < i) printf("\033[7m%c\033[0m", text[j]);   // colours swapped = filled
                else printf("%c", text[j]);
            }
            printf("]");
            fflush(stdout);
            wait_ms(100);
        }
        printf("\n");
    }

    if (style < 2) {
        printf("\r                                        \r");   // wipe the line
    }
}

// Red game over screen. Stops the game when trace reaches 100.
// layer = the layer name shown on screen, like "layer1"
void game_over_if_traced(int trace, const char layer[]) {
    if (trace < 100) return;            // not traced yet, do nothing

    setup_console();                    // make sure colours work on Windows

    // Every line starts with the red colour code and ends with the reset code,
    // so each line is red on its own.
    printf(RED_ON "========================================================" RED_OFF "\n");
    printf(RED_ON " [ALERT] INTRUSION DETECTED" RED_OFF "\n");
    printf(RED_ON "========================================================" RED_OFF "\n");
    printf(RED_ON "VANGUARD has locked your terminal session." RED_OFF "\n");
    unisleep(2000);
    printf(RED_ON "Every keystroke, failed password attempt, and rogue packet has" RED_OFF "\n");
    printf(RED_ON "been written to immutable audit logs." RED_OFF "\n");
    printf("\n");
    unisleep(2000);
    printf(RED_ON "  > Uplink severed: %s@vanguard terminated" RED_OFF "\n", layer);
    unisleep (1500);
    printf(RED_ON "  > Source origin triangulated and flagged" RED_OFF "\n");
    unisleep(1500);
    printf(RED_ON "  > deploying countermeasures..." RED_OFF "\n");
    unisleep(1500);
    printf(RED_ON "your location has been traced." RED_OFF "\n");
    printf(RED_ON "Count your days." RED_OFF "\n");
    printf(RED_ON "========================================================" RED_OFF "\n");
    printf(RED_ON "YOU LOSE.\nGAME OVER\n\n PLAY AGAIN FOR DIFFERENT ENDING." RED_OFF "\n");
    printf(RED_ON "========================================================" RED_OFF "\n");
    fflush(stdout);
    exit(0);                            // end the whole game
}