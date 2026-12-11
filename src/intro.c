#include <stdio.h>
#include <stdlib.h>

#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define CYAN  "\033[1;36m"
#define RESET "\033[0m"

void wait_ms(int ms);    // in common.c
void matrix_rain(void);  // in effects.c
void fake_hack(void);    // in effects.c
void warning_banner(void);   // in effects.c


// story shown when layer 1 starts
void story_intro(void) {
    char dummy[10];

    matrix_rain();
    fake_hack();
    warning_banner();

    printf("\n");
    printf(RED "============================================================\n" RESET);
    printf(RED "              [ INCOMING TRANSMISSION ]\n" RESET);
    printf(RED "============================================================\n" RESET);
    fflush(stdout);
    wait_ms(800);

    printf("\nYear 2091.\n");
    fflush(stdout);
    wait_ms(600);
    printf("VANGUARD controls every bank, every camera and every secret on Earth.\n");
    fflush(stdout);
    wait_ms(600);
    printf("No one has ever broken in.\n");
    fflush(stdout);
    wait_ms(800);

    printf("\nYou are the first.\n");
    fflush(stdout);
    wait_ms(800);
    printf("\nYour mission: fight through every security layer and take ROOT.\n\n");
    fflush(stdout);
    wait_ms(800);

    printf(CYAN "  Layer 1  ->  read the logs, find the password\n");
    printf("  Layer 2  ->  harder. VANGUARD is watching\n");
    printf("  Layer 3  ->  crack the cipher\n");
    printf("  ROOT     ->  take down VANGUARD\n" RESET);
    fflush(stdout);
    wait_ms(800);

    printf("\nEvery mistake raises your TRACE.\n");
    printf("At 100%%, VANGUARD finds you. And it is over.\n");
    fflush(stdout);
    wait_ms(800);

    printf(GREEN "\nGood luck, guest.\n" RESET);

    printf("\n[ press ENTER to begin ]");
    fflush(stdout);
    fgets(dummy, sizeof(dummy), stdin);
    printf("\n");
}
