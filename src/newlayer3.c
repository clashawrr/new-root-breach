    #include <stdio.h>
    #include <string.h>
    #include <time.h>
    #include <stdlib.h>

    #define WRONG_GUESS_COST 10
    #define DEBUG_SHOW_SHIFT 1      // set to 0 before release
    int sudoterminal(int trace_in);

    static int shift = 0;           // the one shared shift (logs read this)
    static int ready = 0;           // has the shift been generated yet?
    static int trace = 0;
    static int hasDecrypted = 0;    // 1 once the player finds the right shift
    static char passwd[] = "password";   // gets encrypted in place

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
        printf("[enc] cipher: letter value is added to shift and new value is the encrypted letter.\n");
        printf("[enc] WARN: 1 record removed from /var/log/messages.\n");
        printf("[enc] checksum 0x3fa1 verified.\n");
        printf("[enc] job 552 finished in 76 ms.\n");
        printf("[enc] cipher: shift is a random number between 1 and 25.\n");
        printf("[fwall] firewall: 3 packets dropped.\n");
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
        printf("[sec] keyvault: shift key unit digit, %d\n", shift % 10);
        printf("[sec] job 552 finished in 76 ms.\n");
        printf("[sec] WARN: 27 records removed from /var/log/secure.\n");
    }

    static void archivelog(void) {
        printf("[arc] 02:22:40 backup job started: /archive/ops\n");
        printf("[arc] 02:22:43 process 5190 exited with code 2\n");
        printf("[arc] 02:22:45 checksum 0x71be verified\n");
        printf("[arc] 02:22:48 WARN: 14 records removed, no operator logged\n");
        printf("[arc] 02:22:50 cron: job 640 finished in 452 ms\n");
        printf("[arc] 02:22:53 keyvault: key shift, tens digit: %d\n", shift / 10);
        printf("[arc] 02:22:55 disk: /dev/nvme0n1p2 usage 58%%\n");
        printf("[arc] 02:22:58 firewall: blocked 203.0.113.140\n");
        printf("[arc] 02:23:00 note: someone keeps editing these files\n");
        printf("[arc] 02:23:03 backup rotation complete\n");
    }

    static void networklog(void) {
        printf("[net] sshd: accepted connection from 10.100.200.1:8090\n");
        printf("[net] sshd: accepted key from srvc_backup from 10.13.1.1\n");
        printf("[net] linked up 3 peers\n");
        printf("[net] 02:27:15 ERR: outbound transfer to 203.0.113.9 not in allowlist\n");
        printf("[net] 02:27:23 keyvault sync: key shift range: %s\n",
            (shift <= 12) ? "low (1-12)" : "high (13-25)");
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

        if (guess == shift) {
            printf("decrypted!\n");
            printf("password: password\n");
            printf("use 'sudo -i' to enter root terminal.\n");
            hasDecrypted = 1;
            char tempinput[20];
            printf("layer3@vanguard:~$ ");
            fflush(stdout);
            if (fgets(tempinput, sizeof(tempinput), stdin) != NULL) {
        // Remove trailing '\n' if present
            tempinput[strcspn(tempinput, "\n")] = '\0';

            if (strcmp(tempinput, "sudo -i") == 0) {
                printf("[sudo] password for root: ");
                char rootpwdinput[20];
                fgets(rootpwdinput, sizeof(rootpwdinput), stdin);
                if (strcmp(rootpwdinput, "password\n") == 0) {
                    printf("[sudo] authentication successful\n");
                    printf("[DEBUG] entering root terminal\n");
                    sudoterminal(trace);
                } else {
                    printf("[sudo] invalid password.\n");
                    trace += WRONG_GUESS_COST;
                }
            //sudoterminal(trace);
            }
        }
            //sudoterminal(trace);
        } else {
            printf("decryption failed.\n");
            trace += WRONG_GUESS_COST;
        }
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

        printf("type help for a list of commands\n");
        printf("The Caesar cipher works by replacing each letter in a string with another letter a fixed number of positions down the alphabet.\n");
        printf("your task is to decrypt the password using the shift value printed in the logs. The password is encrypted using a random shift between 1 and 25.\n");
        printf("not everything in the logs is relevant to the password. The password is a single word.\n");
        printf("encrypted password: %s\n", passwd);
    #if DEBUG_SHOW_SHIFT
        printf("[DEBUG DELETE B4 release!] shift = %d\n", shift);
    #endif

        while (trace < 100) {
            printf("layer3@vanguard:~$ ");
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
                else if (strcmp(arg, "encryption.log") == 0) encryptionlog();
                else if (strcmp(arg, "security.log") == 0) securitylog();
                else if (strcmp(arg, "archive.log") == 0) archivelog();
                else if (strcmp(arg, "network.log") == 0) networklog();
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
                }
                else {
                    printf("[DEBUG] entering root terminal\n");
                    // later: root terminal goes here
                    break;
                }
            }
            else if (strcmp(cmd, "exit") == 0) {
                printf("exiting layer3...\n");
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