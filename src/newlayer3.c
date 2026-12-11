#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

#define WRONG_GUESS_COST 20     // for debug only
#define DEBUG_SHOW_SHIFT 1      // set to 0 before release
#define GREEN "\033[1;32m"
#define RESET "\033[0m"
#define RED   "\033[1;31m"
#define CYAN "\033[1;36m";

// Provided by other files
int sudoterminal(int trace_in);
void decryptanimation(void);
void spinforsec(int n);
void unisleep(int nms);

static int shift = 0;                // the one shared shift (logs read this)
static int ready = 0;                // has the shift been generated yet?
static int trace = 0;
static char passwd[] = "backdoor";   // gets encrypted in place
static int hasDecrypted = 0;         // 1 once the player finds the right shift

// code for windows terminal font coloring
void enable_red_ansi(void) {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleMode(hOut, &mode)) {
        SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

// returns 1 if n is prime, 0 if not
static int is_prime(int n) {
    if (n < 2) return 0;              // 0 and 1 are not prime
    for (int i = 2; i < n; i++) {
        if (n % i == 0) return 0;     // found a divisor
    }
    return 1;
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

        printf("Every keystroke, failed cipher attempt, and rogue packet has\n");
        printf("been written to immutable audit logs.\n\n");
        fflush(stdout);
        unisleep(5000);

        printf("  > Uplink severed: layer3@vanguard terminated\n");
        fflush(stdout);
        unisleep(1000);

        printf("  > Source origin triangulated and flagged\n");
        fflush(stdout);
        unisleep(1000);

        printf("  > deploying countermeasures...");
        fflush(stdout);
        spinforsec(5);

        printf("\n");
        printf("your location has been traced.\n");
        printf("Count your days.\n");
        printf("============================================================\n");
        printf("YOU LOSE\nGAME OVER\n\n PLAY AGAIN FOR A DIFFERENT ENDING.\n");
        printf("============================================================\n");
        printf(RESET);
        fflush(stdout);
        exit(0);
    }
}

// Encrypts str in place with a random shift (1..25), stores it in out_shift
static int caesar_random_shift(char *str, int *out_shift) {
    int s = (rand() % 25) + 1;
    if (out_shift != NULL) {
        *out_shift = s;
    }

    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (c >= 'a' && c <= 'z') {
            str[i] = (char)('a' + ((c - 'a' + s) % 26));
        } else if (c >= 'A' && c <= 'Z') {
            str[i] = (char)('A' + ((c - 'A' + s) % 26));
        }
    }
    return s;
}

/* ---------- log files ---------- */

static void encryptionlog(void) {
    printf("[enc] vgcrypt-2.4 loaded\n");
    printf("[cfdisk] disk: /dev/nvme0n1 usage 71%%.\n");
    printf("[enc] process 4581 exited with code 1.\n");
    printf("[enc] process 7522 exited with code 1.\n");
    printf("[enc] WARN: 12 records removed from /var/log/secure.\n");
    printf("[enc] WARN: 3 records removed from /var/log/auth.log.\n");
    printf("[enc] keyvault: values logged before a KEY ROTATED event are to be ignored.\n");
    printf("[enc] WARN: 1 record removed from /var/log/messages.\n");
    printf("[enc] NOTE: checksum 0x3fa1 verified.\n");
    printf("[enc] job 552 finished in 76 ms.\n");
    printf("[enc] NOTE: cipher: shift is a random number between 1 and 25.\n");
    printf("[fwall]  NOTE firewall: 3 packets dropped.\n");
    printf("[netsh] sshd: accepted connection from 192.168.1.100\n");
    printf("[netsh] sshd: accepted key from srvc_backup from 10.13.1.1\n");
}

static void securitylog(void) {
    printf("[sec] sshd: accepted connection from 10.1.6.1\n");
    printf("[sec] WARN: 3 failed logins from /usr/admin\n");
    printf("[sec] WARN: 1 failed login from /usr/guest\n");
    printf("[sec] WARN: 9 failed logins from admin at 10.0.4.17\n");
    printf("[sec] firewall: blocked ip 10.0.0.5\n");
    printf("[sec] process 4021 exited with code 1.\n");
    printf("[sec] process 3862 exited with code 1.\n");
    printf("[sec] checksum 0x9f2a verified.\n");
    printf("[cfdisk] disk: /dev/nvme0n1p2 usage 71%%.\n");
    // old key (decoy: says the opposite)
    if (is_prime(shift % 10)) printf("[sec] 02:19:02 keyvault: shift key unit digit is not prime\n");
    else printf("[sec] 02:19:02 keyvault: shift key unit digit is prime\n");
    printf("[sec] 02:19:30 keyvault: KEY ROTATED\n");
    // current key (real)
    if (is_prime(shift % 10)) printf("[sec] 02:19:41 keyvault: shift key unit digit is prime\n");
    else printf("[sec] 02:19:41 keyvault: shift key unit digit is not prime\n");
    printf("[sec] 02:19:50 job 552 finished in 76 ms.\n");
    printf("[sec] 02:19:58 WARN: 27 records removed from /var/log/secure.\n");
}

static void archivelog(void) {
    printf("[arc] 02:22:05 backup job started: /archive/ops\n");
    printf("[arc] 02:22:09 process 5190 exited with code 2\n");
    printf("[arc] 02:22:12 checksum 0x71be verified\n");
    // old key (decoy)
    if ((shift / 10) % 2 == 0) printf("[arc] 02:22:20 keyvault: key shift tens digit is not a multiple of 2\n");
    else printf("[arc] 02:22:20 keyvault: key shift tens digit is a multiple of 2\n");
    printf("[arc] 02:22:33 WARN: 14 records removed, no operator logged\n");
    printf("[arc] 02:22:47 keyvault: KEY ROTATED\n");
    // current key (real)
    if ((shift / 10) % 2 == 0) printf("[arc] 02:22:53 keyvault: key shift tens digit is a multiple of 2\n");
    else printf("[arc] 02:22:53 keyvault: key shift tens digit is not a multiple of 2\n");
    printf("[arc] 02:22:55 disk: /dev/nvme0n1p2 usage 58%%\n");
    printf("[arc] 02:22:58 firewall: blocked 203.0.113.140\n");
    printf("[arc] 02:23:00 note: someone keeps editing these files\n");
    printf("[arc] 02:23:03 backup rotation complete\n");
}

static void networklog(void) {
    printf("[net] 02:26:40 sshd: accepted connection from 10.100.200.1:8090\n");
    printf("[net] 02:26:52 sshd: accepted key from srvc_backup from 10.13.1.1\n");
    printf("[net] 02:26:58 linked up 3 peers\n");
    // old key (decoy)
    if (shift <= 12) printf("[net] 02:27:03 keyvault sync: key shift range: 13-25\n");
    else printf("[net] 02:27:03 keyvault sync: key shift range: 1-12\n");
    printf("[net] 02:27:15 ERR: outbound transfer to 203.0.113.9 not in allowlist\n");
    printf("[net] 02:27:19 keyvault: KEY ROTATED\n");
    // current key (real)
    if (shift <= 12) printf("[net] 02:27:23 keyvault sync: key shift range: 1-12\n");
    else printf("[net] 02:27:23 keyvault sync: key shift range: 13-25\n");
    printf("[net] 02:27:25 cron: job 391 finished in 120 ms\n");
    printf("[net] 02:27:28 ERR: trace route requested by VANGUARD\n");
    printf("[net] 02:27:30 firewall: blocked 203.0.113.140\n");
    printf("[net] 02:27:32 link idle\n");
}

/* ---------- decrypt ---------- */

static void do_decrypt(const char *arg) {
    int guess;

    if (sscanf(arg, "%d", &guess) != 1) {
        printf("usage: decrypt <shift>\n");
        return;
    }
    if (guess < 1 || guess > 25) {
        printf("decrypt: shift must be between 1 and 25\n");
        return;
    }

    decryptanimation();

    if (guess == shift) {
        printf("decryption successful!\n\n");
        hasDecrypted = 1;
        printf(GREEN "password: backdoor" RESET "\n");
        printf("use 'sudo -i' to enter root terminal.\n");
    } else {
        printf(RED"decryption failed.\n"RESET);
        trace += WRONG_GUESS_COST;
    }
    check_game_over();
}

/* ---------- entry point ---------- */

int run_new_layer3(int trace_in) {
    char input[100];
    char cmd[32];
    char arg[64];

    trace = trace_in;

    // generate the shift once per game launch
    if (ready == 0) {
        srand((unsigned int)time(NULL));
        caesar_random_shift(passwd, &shift);
        ready = 1;
    }
    printf(GREEN"=== LAYER 3: SUDO PASSWORD CIPHER ==="RESET"\n\n");
    printf("type help for a list of commands\n\n");
    printf("a password has been intercepted.\n");
    //printf("The Caesar cipher works by replacing each letter in a string with another letter a fixed number of positions down the alphabet.\n\n");
   
    printf("Caesar Cipher: It is a secret code technique in which each letter of a message is replaced by another letter\n");
    printf("by shifting it a fixed number of places in the alphabet.\n\n");
    printf("Example:\n");
    printf("- A -> D\n");
    printf("- B -> E\n");
    printf("- C -> F\n");
    printf("If we shift every letter by 3 places:\n\n");
    printf("HELLO -> KHOOR\n\n");
    printf("It is like moving letters forward in the alphabet to create a secret message!\n");
    
    printf("not everything in the logs is relevant to the password. The password is a single word.\n\n");
     printf("your task is to decrypt the password using the shift value printed in the logs.\n\n");
    printf("encrypted password: %s\n\n", passwd);
#if DEBUG_SHOW_SHIFT
    //printf("[DEBUG DELETE B4 release!] shift = %d\n", shift);
#endif

    while (trace < 100) {
        printf(GREEN "layer3@vanguard:~$ "RESET);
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

        if (strcmp(cmd, "help") == 0) {
            printf("available commands:\n");
            printf("GENERAL:\n");
            printf("  ls  cat  whoami  pwd  hostname  man  clear  exit\n");
            printf("ACCESS:\n");
            printf("  trace  status  decrypt  sudo\n\n");
            printf("type 'man <command>' for details of usage of command.\n\n");
        }
        else if (strcmp(cmd, "ls") == 0) {
            printf("encryption.log\n");
            printf("security.log\n");
            printf("archive.log\n");
            printf("network.log\n");
        }
        else if (strcmp(cmd, "cat") == 0) {
            if (arg[0] == '\0') printf("cat: missing file operand\n");
            else if (strcmp(arg, "encryption.log") == 0) {
                printf("\n");
                encryptionlog();
            }
            else if (strcmp(arg, "security.log") == 0) {
                printf("\n");
                securitylog();
            }
            else if (strcmp(arg, "archive.log") == 0) {
                printf("\n");
                archivelog();
            }
            else if (strcmp(arg, "network.log") == 0) {
                printf("\n");
                networklog();
            }
            else printf("cat: %s: No such file or directory\n", arg);
        }
        else if (strcmp(cmd, "decrypt") == 0) {
            do_decrypt(arg);
        }
        else if (strcmp(cmd, "sudo") == 0) {
            if (strcmp(arg, "-i") != 0) {
                printf("usage: sudo -i\n");
            }
            else if (hasDecrypted == 0) {
                printf("sudo: authentication failure\n");
                trace += WRONG_GUESS_COST;
                check_game_over();
            }
            else {
                char pw[40];
                printf("[sudo] password for root: ");
                fflush(stdout);

                if (fgets(pw, sizeof(pw), stdin) == NULL) {
                    break;
                }
                pw[strcspn(pw, "\n")] = '\0';

                if (strcmp(pw, "backdoor") == 0) {
                    printf("[sudo] authentication successful\n");
                    trace = sudoterminal(trace);
                    break;      // leave layer 3 when the root session ends
                }
                else {
                    printf("sudo: incorrect password\n");
                    trace += WRONG_GUESS_COST;
                    check_game_over();
                }
            }
        }
        else if (strcmp(cmd, "exit") == 0) {
            printf("session terminated\n");
            exit(0);
        }
        else if (strcmp(cmd, "clear") == 0) {
            printf("warning: clear will clear the terminal, wiping everything printed in the terminal.\n");
            printf("type clear--no-preserve to override this failsafe.\n");
        }
        else if (strcmp(cmd, "clear--no-preserve") == 0) {
            printf("\033[2J\033[3J\033[H");
        }
        else if (strcmp(cmd, "whoami") == 0) {
            printf("layer3\n");
        }
        else if (strcmp(cmd, "pwd") == 0) {
            printf("/home/layer3\n");
        }
        else if (strcmp(cmd, "hostname") == 0) {
            printf("vanguard\n");
        }
        else if (strcmp(cmd, "layer3") == 0) {
            printf("layer3: already in layer3\n");
        }
        else if (strcmp(cmd, "trace") == 0) {
            printf("trace: %d%%\n", trace);
        }
        else if (strcmp(cmd, "status") == 0) {
            printf("status: secure\n");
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
            else if (strcmp(arg, "decrypt") == 0) {
                printf("decrypt: usage: decrypt <shift>\n");
                printf("tries a shift value on the encrypted password.\n");
            }
            else if (strcmp(arg, "sudo") == 0) {
                printf("sudo: usage: sudo -i\n");
                printf("opens a root session. requires the decrypted password.\n");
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