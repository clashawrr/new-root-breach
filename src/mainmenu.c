#include <stdio.h>
#include <string.h>
#define CLEAR_SCREEN "\033[2J\033[3J\033[H"
extern int isVanguardDisabled;
void run_boot(void);
int run_layer1(int trace_in);
int run_layer2(int trace_in);
int run_new_layer3(int trace_in);
int sudoterminal(int trace_in);

void mainmenu(void){
    printf(CLEAR_SCREEN);
    fflush(stdout);
    printf("[placeholder] rootbreach alpha\n\n");
    printf("resize your terminal to fullscreen for best experience.\n\n");
    printf("for best experience, use either:\n");
    printf("Windows 10 1511+ \n");
    printf("Windows 11\n");
    printf("All macOS versions\n");
    printf("All linux kernels\n");
    printf("[start] to start\n");
    printf("[exit] to exit\n");
    char input[100];
    while (1){
        printf("> ");
        fflush(stdout);
        if (fgets(input, sizeof(input), stdin) == NULL){
            break;
        }
        if (strncmp(input, "start", 5) == 0){
            run_boot();
            run_layer1(0);      // layer1 -> layer2 -> layer3 -> root, trace carried through
            return;
        }
        else if (strncmp(input, "exit", 4) == 0) return;
        else if (strncmp(input, "sudodevlayer3", 13) == 0){
            isVanguardDisabled = 1;
            sudoterminal(0);
        }
        else if (strncmp(input, "evanguardlayer3", 15) == 0){
            isVanguardDisabled = 0;
            sudoterminal(0);
        }
        else if (strncmp(input, "layer1", 6) == 0){
            run_layer1(0);
        }
        else if (strncmp(input, "layer2", 6) == 0){
            run_layer2(0);
        }
        else if (strncmp(input, "layer3", 6) == 0){
            run_new_layer3(0);
        }
        else if (strncmp(input, "help", 4) == 0){
            printf("available commands:\n");
            printf("  start - start the game\n");
            printf("  exit - exit the program\n");
            printf("  layer1 - enter layer1 (for testing)\n");
            printf("  layer2 - enter layer2 (for testing)\n");
            printf("  layer3 - enter layer3 (for testing)\n");
            printf("  sudodevlayer3 - enter root terminal (for testing)\n");
        }
        else printf("invalid command. type 'start' or 'exit'\n");
    }
}