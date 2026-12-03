#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

void encryptionlog(void) {
    printf("encryption.log:\n");
}

void securitylog(void) {
    printf("security.log:\n");
}

void archivelog(void) {
    printf("archive.log:\n");
}

void networklog(void) {
    printf("network.log:\n");
}
void caesar_random_shift(char *str, int *out_shift) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }

    int shift = (rand() % 25) + 1; /* Random shift in 1..25 */
    if (out_shift != NULL) {
        *out_shift = shift;
    }

    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (c >= 'a' && c <= 'z') {
            str[i] = (char)('a' + ((c - 'a' + shift) % 26));
        } else if (c >= 'A' && c <= 'Z') {
            str[i] = (char)('A' + ((c - 'A' + shift) % 26));
        }
    }
    printf("Encrypted password: %s\n", str);
    printf("[DEBUG]: Random shift used: %d\n", shift);
}
int run_new_layer3(void) {
    char input[100];
    char passwd[]="password"; //change later
    int shift=0;
    caesar_random_shift(passwd, &shift);
    while (1) {
        printf("layer3@vanguard:~$ ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "help") == 0) {
            printf("available commands:\n");
            printf("GENERAL:\n");
            printf("  ls  cat  whoami  pwd  hostname  man  clear  exit\n");
            printf("ACCESS:\n");
            printf("  trace  status  layer3\n\n");
            printf("type 'man <command>' for details of usage of command.\n\n");
        } else if (strcmp(input, "cat encryption.log") == 0) {
            encryptionlog();
        } else if (strcmp(input, "cat security.log") == 0) {
            securitylog();
        } else if (strcmp(input, "cat archive.log") == 0) {
            archivelog();
        } else if (strcmp(input, "cat network.log") == 0) {
            networklog();
        } else if (strcmp(input, "exit") == 0) {
            printf("exiting layer3...\n");
            break;
        } else if (strcmp(input, "ls") == 0) {
            printf("encryption.log\n");
            printf("security.log\n");
            printf("archive.log\n");
            printf("network.log\n");
        } else if (strcmp(input, "clear") == 0) {
            printf("warning: clear will clear the terminal, wiping everything printed in the terminal.\n");
            printf("type clear--no-preserve to override this failsafe.\n");
        } else if (strcmp(input, "clear--no-preserve") == 0) {
            printf("\033[2J\033[3J\033[H");
        } else if (strcmp(input, "whoami") == 0) {
            printf("layer3\n");
        } else if (strcmp(input, "pwd") == 0) {
            printf("/home/layer3\n");
        } else if (strcmp(input, "hostname") == 0) {
            printf("vanguard\n");
        } else if (strcmp(input, "man") == 0) {
            printf("man: usage: man <command>\n");
        } else if (strcmp(input, "layer3") == 0) {
            printf("layer3: already in layer3\n");
        } else if (strcmp(input, "trace") == 0) {
            printf("trace: 100%%\n");
        } else if (strcmp(input, "status") == 0) {
            printf("status: secure\n");
        } 
          else if (strcmp(input, "man ls") == 0) {
            printf("ls: usage: ls\n");
            printf("lists all files in the current directory.\n");
        } else if (strcmp(input, "man cat") == 0) {
            printf("cat: usage: cat <filename>\n");
            printf("displays the contents of the specified file.\n");
        } else if (strcmp(input, "man whoami") == 0) {
            printf("whoami: usage: whoami\n");
            printf("displays the current username.\n");
        } else if (strcmp(input, "man pwd") == 0) {
            printf("pwd: usage: pwd\n");
            printf("displays the current working directory.\n");
        } else if (strcmp(input, "man hostname") == 0) {
            printf("hostname: usage: hostname\n");
            printf("displays the hostname of the system.\n");
        } else if (strcmp(input, "man clear") == 0) {
            printf("clear: usage: clear\n");
            printf("clears the terminal screen only if used with the flag --no-preserve.\n");
        } else if (strcmp(input, "man trace") == 0) {
            printf("trace: usage: trace\n");
            printf("displays the current trace percentage.\n");
        } else if (strcmp(input, "man status") == 0) {
            printf("status: usage: status\n");
            printf("displays the current security status.\n");
        } else if (strcmp(input, "man layer3") == 0) {
            printf("layer3: usage: layer3\n");
            printf("enters layer 3 of the system.\n");
        } else if (strcmp(input, "man exit") == 0) {
            printf("exit: usage: exit\n");
            printf("exits the current layer or session.\n");
        } else if (strcmp(input, "man man") == 0) {
            printf("man: usage: man <command>\n");
            printf("displays the manual for the specified command.\n");
        } else if (strcmp(input, "man clear--no-preserve") == 0) {
            printf("clear--no-preserve: usage: clear--no-preserve\n");
            printf("clears the terminal screen without preserving any output.\n");
        } 
        // write code here: if strcmp is decrypt <shift> print "decrypted!"

    
        else {
            printf("Unknown command: %s\n", input);
        }
    }
    return 0;
}