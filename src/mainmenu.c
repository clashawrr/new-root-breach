#include <stdio.h>
#include <string.h>
#define CLEAR_SCREEN "\033[2J\033[3J\033[H"

void run_boot(void);
void run_terminal(void);
void mainmenu(void){
    printf(CLEAR_SCREEN);
    fflush(stdout);
    printf("[placeholder] rootbreach v0.1\n\n");
    printf("resize your terminal to fullscreen for best experience.\n\n");
    printf("[start] to start\n");
    printf("[exit] to exit\n");
    char input[10];
    while (1){
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL){
            break;
        }
        if (strncmp(input, "start",5)==0){
            run_boot();
            run_terminal();
            return;
        }
        else if (strncmp(input, "exit",4)==0) return;
        
        else printf("invalid command. type 'start' or 'exit'\n");
}
}