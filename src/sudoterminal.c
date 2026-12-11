    #include <stdio.h>
    #include <string.h>
    #define RESET "\033[0m"
    #define RED   "\033[1;31m"
    #include <stdlib.h>


    int isVanguardDisabled=0;
    void enable_red_ansi(void);
    void run_deploy_sequence(void);
    void disablevanguard(void);
    void unisleep(int i);
    void spinforsec(int i);
    void enable_red_ansi(void);
  
    // Takes the current trace, returns it when the root session ends.
    int sudoterminal(int trace_in) {
        char input[100];
        char cmd[32];
        char arg[64];
        int trace = trace_in;

        printf("type help for a list of commands\n");
        printf("deploy only after disabling VANGUARD or face the consequences.\n\n");

        while (trace < 100) {
            printf(RED"root@vanguard:~# "RESET);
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
                printf("  trace  status  deploy  vanguard \n\n");
                printf("type 'vanguard' for details of usage of the command\n");
                printf("type 'man <command>' for details of usage of command.\n\n");
            }
            else if (strcmp(cmd, "ls") == 0) {
                // TODO: root files go here
                printf("(empty)\n");
            }
            else if (strcmp(cmd, "cat") == 0) {
                if (arg[0] == '\0') printf("cat: missing file operand\n");
                else printf("cat: %s: No such file or directory\n", arg);
            }
            else if (strcmp(cmd, "vanguard")==0){
                printf("vanguard usage: vanguard--disable | vanguard--status\n");
            }
            else if (strcmp(cmd, "vanguard--disable")==0){
                if (isVanguardDisabled==0){
                    isVanguardDisabled=1;
                    //printf("vanguard: disabled\n");
                    disablevanguard();
                }
                else{
                    printf("vanguard: already disabled\n");
                }
            }
            else if (strcmp(cmd, "vanguard--status")==0){
                if (isVanguardDisabled==0){
                    printf("vanguard: enabled\n");
                }
                else{
                    printf("vanguard: disabled\n");
                }
            }
            
            
            else if (strcmp(cmd, "whoami") == 0) {
                printf("root\n");
            }
            else if (strcmp(cmd, "ls") == 0) {
            }
            else if (strcmp(cmd, "deploy") == 0) {
                // TODO: write what deploy does
                if (isVanguardDisabled==0){
                    enable_red_ansi();
                    printf("\n" RED);
                    printf("============================================================\n");
                    printf(" [ALERT] INTRUSION DETECTED\n");
                    printf("============================================================\n");
                    printf("you were trying to run malware.\n");
                    unisleep(1000);
                    printf("VANGUARD has locked your terminal session.\n");
                    fflush(stdout);
                    unisleep(2000);

                    printf("Every keystroke, failed cipher attempt, and rogue packet has\n");
                    printf("been written to immutable audit logs.\n\n");
                    fflush(stdout);
                    unisleep(5000);

                    printf("  > Uplink severed: root@vanguard terminated\n");
                    fflush(stdout);
                    unisleep(1000);

                    printf("  > Source origin triangulated and flagged\n");
                    fflush(stdout);
                    unisleep(1000);

                    printf("  > deploying countermeasures...");
                    fflush(stdout);
                    spinforsec(5);

                    printf("\n");
                    printf("your location has been traced\n");
                    printf("Count your days.\n");
                    printf("============================================================\n");
                    printf("    YOU LOSE\nGAME OVER\n\n PLAY AGAIN FOR DIFFERENT ENDING.\n ");
                    printf("============================================================\n");
                    printf(RESET);
                    fflush(stdout);
                    exit(0);
                

                }
                else{
                    run_deploy_sequence();
                }
            
            }
            else if (strcmp(cmd, "exit") == 0) {
                break;
            }
            else if (strcmp(cmd, "clear") == 0) {
                printf("warning: clear will clear the terminal, wiping everything printed in the terminal.\n");
                printf("type clear--no-preserve to override this failsafe.\n");
            }
            else if (strcmp(cmd, "clear--no-preserve") == 0) {
                printf("\033[2J\033[3J\033[H");
            }
            else if (strcmp(cmd, "pwd") == 0) {
                printf("/root\n");
            }
            else if (strcmp(cmd, "hostname") == 0) {
                printf("vanguard\n");
            }
            else if (strcmp(cmd, "trace") == 0) {
                printf("trace: %d%%\n", trace);
            }
            else if (strcmp(cmd, "status") == 0) {
                printf("status: root access\n");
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
                else if (strcmp(arg, "deploy") == 0) {
                    printf("deploy: usage: deploy\n");
                    printf("deploys malware\n");
                }
                else if (strcmp(arg, "exit") == 0) {
                    printf("exit: usage: exit\n");
                    printf("exits the current session.\n");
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

        return trace;
    }