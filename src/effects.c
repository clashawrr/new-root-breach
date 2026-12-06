#include <stdio.h>
#include <stdlib.h>

#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define RESET "\033[0m"

void wait_ms(int ms);    // in common.c


// falling 0s and 1s
void matrix_rain(void) {
    int row, col;

    for (row = 0; row < 12; row++) {
        for (col = 0; col < 50; col++) {
            if (rand() % 4 == 0)
                printf(GREEN "%d" RESET, rand() % 2);
            else
                printf(" ");
        }
        printf("\n");
        fflush(stdout);
        wait_ms(80);
    }
}


// fake hacking commands
void fake_hack(void) {
    printf(GREEN);
    printf("root@ghost:~# nmap -p- vanguard.corp\n");
    fflush(stdout);
    wait_ms(600);
    printf("22/tcp     open   ssh\n");
    fflush(stdout);
    wait_ms(300);
    printf("443/tcp    open   https\n");
    fflush(stdout);
    wait_ms(300);
    printf("9001/tcp   open   vanguard-core\n");
    fflush(stdout);
    wait_ms(600);
    printf("root@ghost:~# ./exploit --target vanguard.corp\n");
    fflush(stdout);
    wait_ms(600);
    printf("[*] bypassing firewall... done\n");
    fflush(stdout);
    wait_ms(500);
    printf("[*] injecting payload... done\n");
    fflush(stdout);
    wait_ms(500);
    printf("[+] connection established\n" RESET);
    fflush(stdout);
    wait_ms(700);
}


// red warning box
void warning_banner(void) {
    printf("\n");
    printf(RED "+--------------------------------------------------------+\n");
    printf("|   +WARNING+  Illegal network connection beyond login   |\n");
    printf("|       You are at the point of NO RETURN                |\n");
    printf("|   Your activity will be keylogged and timestamped      |\n");
    printf("+--------------------------------------------------------+\n" RESET);
    fflush(stdout);
    wait_ms(1200);
}
