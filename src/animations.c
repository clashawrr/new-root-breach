#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define GREEN "\033[1;32m"
#define RESET "\033[0m"

/* ---------- timing (works on Windows, Linux, macOS) ---------- */

static void sleep_ms(unsigned int ms) {
    if (ms == 0) {
        return;
    }
#ifdef _WIN32
    Sleep(ms);
#else
    struct timespec req;
    req.tv_sec = (time_t)(ms / 1000u);
    req.tv_nsec = (long)((ms % 1000u) * 1000000L);
    while (nanosleep(&req, &req) == -1) {
        if (errno != EINTR) {
            break;
        }
    }
#endif
}

static double now_seconds(void) {
#ifdef _WIN32
    static LARGE_INTEGER freq = {0};
    LARGE_INTEGER counter;
    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
#endif
}

static void setup_console(void) {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    SetConsoleOutputCP(CP_UTF8);
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | 0x0004);   // enable ANSI colors
    }
#endif
}

void spinforsec(int n) {
    if (n <= 0) {
        return;
    }

    setup_console();

    const char frames[4] = {'|', '/', '-', '\\'};
    double start = now_seconds();
    double target = (double)n;
    int idx = 0;

    while ((now_seconds() - start) < target) {
        printf("\r%c ", frames[idx % 4]);
        fflush(stdout);
        idx++;
        sleep_ms(100);
    }

    printf("\r  \r");
    fflush(stdout);
}

void decryptanimation(void) {
    static const char *eighths[8] = {" ", "▏", "▎", "▍", "▌", "▋", "▊", "▉"};
    const int bar_width = 32;
    const int substeps_per_cell = 8;
    const int total_substeps = bar_width * substeps_per_cell;
    char bar_buf[512];
    char last_line[1024] = "";
    char cur_line[1024];

#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    static LARGE_INTEGER freq = {0};
    LARGE_INTEGER counter;
    SetConsoleOutputCP(CP_UTF8);
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | 0x0004);
    }
    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }
    QueryPerformanceCounter(&counter);
    double start = (double)counter.QuadPart / (double)freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    double start = (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
#endif

    for (;;) {
#ifdef _WIN32
        QueryPerformanceCounter(&counter);
        double now = (double)counter.QuadPart / (double)freq.QuadPart;
#else
        clock_gettime(CLOCK_MONOTONIC, &ts);
        double now = (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
#endif
        double elapsed = now - start;
        if (elapsed < 0.0) {
            elapsed = 0.0;
        }
        if (elapsed > 7.0) {
            elapsed = 7.0;
        }

        double ratio = elapsed / 7.0;
        int sub_pos = (int)(ratio * total_substeps + 0.5);
        if (sub_pos > total_substeps) {
            sub_pos = total_substeps;
        }

        int full_cells = sub_pos / substeps_per_cell;
        int remainder = sub_pos % substeps_per_cell;
        int percent = (int)(ratio * 100.0 + 0.5);
        if (percent > 100) {
            percent = 100;
        }

        bar_buf[0] = '\0';
        for (int i = 0; i < bar_width; i++) {
            if (i < full_cells) {
                strcat(bar_buf, "▉");
            } else if (i == full_cells && full_cells < bar_width && remainder > 0) {
                strcat(bar_buf, eighths[remainder]);
            } else {
                strcat(bar_buf, " ");
            }
        }

        snprintf(cur_line, sizeof(cur_line), "\rdecrypting [%s] %3d%%", bar_buf, percent);
        if (strcmp(cur_line, last_line) != 0) {
            fputs(cur_line, stdout);
            fflush(stdout);
            strcpy(last_line, cur_line);
        }

        if (elapsed >= 7.0) {
            break;
        }

#ifdef _WIN32
        Sleep(16);
#else
        struct timespec req = {0, 16 * 1000000L};
        while (nanosleep(&req, &req) == -1 && errno == EINTR) {
        }
#endif
    }

    printf("\n");
    fflush(stdout);
}

void disablevanguard(void) {
    const char spinner[4] = {'|', '/', '-', '\\'};
    static const char *eighths[8] = {" ", "▏", "▎", "▍", "▌", "▋", "▊", "▉"};
    const int bar_width = 32;
    const int substeps_per_cell = 8;
    const int total_substeps = bar_width * substeps_per_cell;
    char bar_buf[512];
    char last_line[1024] = "";
    char cur_line[1024];

#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    static LARGE_INTEGER freq = {0};
    LARGE_INTEGER counter;
    SetConsoleOutputCP(CP_UTF8);
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | 0x0004);
    }
    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }
    QueryPerformanceCounter(&counter);
    double start = (double)counter.QuadPart / (double)freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    double start = (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
#endif

    /* Stage 1: stick spinner for 5.0 seconds */
    int spin_idx = 0;
    for (;;) {
#ifdef _WIN32
        QueryPerformanceCounter(&counter);
        double now = (double)counter.QuadPart / (double)freq.QuadPart;
#else
        clock_gettime(CLOCK_MONOTONIC, &ts);
        double now = (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
#endif
        double elapsed = now - start;
        if (elapsed >= 5.0) {
            break;
        }

        printf("\rconnecting to VANGUARD server %c", spinner[spin_idx % 4]);
        fflush(stdout);
        spin_idx++;

#ifdef _WIN32
        Sleep(75);
#else
        struct timespec req = {0, 75 * 1000000L};
        while (nanosleep(&req, &req) == -1 && errno == EINTR) {
        }
#endif
    }
    printf("\rconnecting to VANGUARD server " GREEN "[CONNECTED]" RESET "  \n");
    fflush(stdout);

    /* Stage 2: very smooth progress bar for 10.0 seconds */
#ifdef _WIN32
    QueryPerformanceCounter(&counter);
    start = (double)counter.QuadPart / (double)freq.QuadPart;
#else
    clock_gettime(CLOCK_MONOTONIC, &ts);
    start = (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
#endif

    for (;;) {
#ifdef _WIN32
        QueryPerformanceCounter(&counter);
        double now = (double)counter.QuadPart / (double)freq.QuadPart;
#else
        clock_gettime(CLOCK_MONOTONIC, &ts);
        double now = (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
#endif
        double elapsed = now - start;
        if (elapsed < 0.0) {
            elapsed = 0.0;
        }
        if (elapsed > 10.0) {
            elapsed = 10.0;
        }

        double ratio = elapsed / 10.0;
        int sub_pos = (int)(ratio * total_substeps + 0.5);
        if (sub_pos > total_substeps) {
            sub_pos = total_substeps;
        }

        int full_cells = sub_pos / substeps_per_cell;
        int remainder = sub_pos % substeps_per_cell;
        int percent = (int)(ratio * 100.0 + 0.5);
        if (percent > 100) {
            percent = 100;
        }

        bar_buf[0] = '\0';
        for (int i = 0; i < bar_width; i++) {
            if (i < full_cells) {
                strcat(bar_buf, "▉");
            } else if (i == full_cells && full_cells < bar_width && remainder > 0) {
                strcat(bar_buf, eighths[remainder]);
            } else {
                strcat(bar_buf, " ");
            }
        }

        snprintf(cur_line, sizeof(cur_line), "\rdisabling VANGUARD [%s] %3d%%", bar_buf, percent);
        if (strcmp(cur_line, last_line) != 0) {
            fputs(cur_line, stdout);
            fflush(stdout);
            strcpy(last_line, cur_line);
        }

        if (elapsed >= 10.0) {
            break;
        }

#ifdef _WIN32
        Sleep(16);
#else
        struct timespec req = {0, 16 * 1000000L};
        while (nanosleep(&req, &req) == -1 && errno == EINTR) {
        }
#endif
    }
    printf(" -> " GREEN "[DISABLED]" RESET "\n");
    fflush(stdout);
}

/* ---------- stages ---------- */

// Spinner that runs for 'seconds', then prints the result
static void spin_stage(const char *label, const char *done_msg, double seconds) {
    const char frames[4] = {'|', '/', '-', '\\'};
    double start = now_seconds();
    double target = (seconds > 0.0) ? seconds : 0.0;
    int idx = 0;

    while ((now_seconds() - start) < target) {
        printf("\r%s %c                    ", label, frames[idx % 4]);
        fflush(stdout);
        idx++;
        sleep_ms(75);
    }
    printf("\r%s " GREEN "%s" RESET "                    \n", label, done_msg);
}

// Smooth progress bar that fills over 'seconds' using 8 sub-steps per cell
static void bar_stage(const char *label, const char *done_msg, double seconds, int width) {
    static const char *eighths[8] = {" ", "▏", "▎", "▍", "▌", "▋", "▊", "▉"};
    const int substeps_per_cell = 8;
    double start = now_seconds();
    double target = (seconds > 0.0) ? seconds : 0.0;
    int total_substeps;
    char bar_buf[1024];
    char last_line[2048] = "";
    char cur_line[2048];

    if (width < 1) {
        width = 1;
    }
    total_substeps = width * substeps_per_cell;

    for (;;) {
        double elapsed = now_seconds() - start;
        if (elapsed < 0.0) {
            elapsed = 0.0;
        }
        if (elapsed > target) {
            elapsed = target;
        }

        double ratio = (target > 0.0) ? (elapsed / target) : 1.0;
        int sub_pos = (int)(ratio * total_substeps + 0.5);
        if (sub_pos > total_substeps) {
            sub_pos = total_substeps;
        }

        int full_cells = sub_pos / substeps_per_cell;
        int remainder = sub_pos % substeps_per_cell;
        int percent = (int)(ratio * 100.0 + 0.5);
        if (percent > 100) {
            percent = 100;
        }

        bar_buf[0] = '\0';
        for (int i = 0; i < width; i++) {
            if (i < full_cells) {
                strcat(bar_buf, "#");
            } else if (i == full_cells && full_cells < width && remainder > 0) {
                strcat(bar_buf, eighths[remainder]);
            } else {
                strcat(bar_buf, "-");
            }
        }

        snprintf(cur_line, sizeof(cur_line), "\r%s [%s] %3d%%", label, bar_buf, percent);
        if (strcmp(cur_line, last_line) != 0) {
            fputs(cur_line, stdout);
            fflush(stdout);
            strcpy(last_line, cur_line);
        }

        if (elapsed >= target) {
            break;
        }
        sleep_ms(16);
    }
    printf(" -> " GREEN "%s" RESET "\n", done_msg);
}

/* ---------- shutdown log ---------- */

static const char *shutdown_lines[] = {
    "[  OK  ] Removed slice Slice /system/modprobe.",
    "[  OK  ] Stopped target Bluetooth Support.",
    "[  OK  ] Stopped target Graphical Interface.",
    "[  OK  ] Stopped target Multi-User System.",
    "[  OK  ] Stopped target Login Prompts.",
    "[  OK  ] Stopped target Sound Card.",
    "[  OK  ] Stopped target Timers.",
    "[  OK  ] Stopped Daily Cleanup of Temporary Directories.",
    "[  OK  ] Stopped Daily apt download activities.",
    "[  OK  ] Stopped Daily apt upgrade and clean activities.",
    "[  OK  ] Stopped Trigger anacron every hour.",
    "[  OK  ] Stopped target System Time Synchronized.",
    "[  OK  ] Stopped target System Time Set.",
    "[  OK  ] Stopped Save/Restore Sound Card State.",
    "[  OK  ] Stopped Manage, Install and Generate Color Profiles.",
    "[  OK  ] Stopped Accounts Service.",
    "[  OK  ] Stopped GNOME Display Manager.",
    "[  OK  ] Stopped Create Volatile Files and Directories.",
    "[  OK  ] Stopped target Local File Systems.",
    "[  OK  ] Unmounted /run/user/1000.",
    "[  OK  ] Unmounted /home.",
    "[  OK  ] Unmounted /boot/efi.",
    "[  OK  ] Stopped File System Check on /dev/disk/by-uuid/8a9b-12c4.",
    "[  OK  ] Removed slice system-systemd\\x2dfsck.slice.",
    "[  OK  ] Stopped target Swaps.",
    "[  OK  ] Deactivated swap /swapfile.",
    "[  OK  ] Reached target Unmount All Filesystems.",
    "[  OK  ] Stopped target Local File Systems (Pre).",
    "[  OK  ] Stopped Remount Root and Kernel File Systems.",
    "[  OK  ] Stopped Create System Users.",
    "[  OK  ] Stopped Create Static Device Nodes in /dev.",
    "[  OK  ] Reached target System Shutdown.",
    "[  OK  ] Reached target Late Shutdown Services.",
    "[  OK  ] Finished System Power Off.",
    "[  OK  ] Reached target System Power Off.",
    "[ 1428.912044] systemd-shutdown[1]: Syncing filesystems and block devices.",
    "[ 1428.934812] systemd-shutdown[1]: Sending SIGTERM to remaining processes...",
    "[ 1428.949102] systemd-shutdown[1]: Sending SIGKILL to remaining processes...",
    "[ 1428.961205] systemd-shutdown[1]: Unmounting file systems.",
    "[ 1428.970411] systemd-shutdown[1]: All filesystems unmounted.",
    "[ 1428.971004] systemd-shutdown[1]: Deactivating swaps.",
    "[ 1428.972190] systemd-shutdown[1]: All swaps deactivated.",
    "[ 1428.973018] systemd-shutdown[1]: Detaching loop devices.",
    "[ 1428.975420] systemd-shutdown[1]: All loop devices detached.",
    "[ 1428.976109] systemd-shutdown[1]: Stopping MD devices.",
    "[ 1428.977002] systemd-shutdown[1]: All MD devices stopped.",
    "[ 1428.978115] systemd-shutdown[1]: Detaching DM devices.",
    "[ 1428.979044] systemd-shutdown[1]: All DM devices detached.",
    "[ 1428.980112] systemd-shutdown[1]: All filesystems, swaps, loop devices, MD devices and DM devices detached.",
    "[ 1429.015330] systemd-shutdown[1]: Syncing filesystems and block devices.",
    "[ 1429.028910] systemd-shutdown[1]: Powering off.",
    "[ 1429.041229] acpi: Preparing to enter system sleep state S5",
    "[ 1429.055812] reached target poweroff",
    "============================================================",
                             "                  VANGUARD IS DEFEATED",
    "============================================================"
};

static void print_shutdown_logs(unsigned int line_delay_ms) {
    int count = (int)(sizeof(shutdown_lines) / sizeof(shutdown_lines[0]));

    printf("\n");
    for (int i = 0; i < count; i++) {
        if (strncmp(shutdown_lines[i], "[  OK  ]", 8) == 0) {
            printf(GREEN "%s" RESET "\n", shutdown_lines[i]);
        } else {
            printf("%s\n", shutdown_lines[i]);
        }
        fflush(stdout);
        sleep_ms(line_delay_ms);
    }
}

/* ---------- entry point ---------- */

void run_deploy_sequence(void) {
    setup_console();

    spin_stage("probing VANGUARD perimeter ports...", "[OPEN]", 2.0);
    spin_stage("gaining access to VANGUARD...", "[GRANTED]", 3.0);
    bar_stage("verifying root access", "[ROOT_OK]", 3.0, 25);
    spin_stage("staging payload module (vg_override.bin)...", "[STAGED]", 3.0);
    bar_stage("masking process ID from audit buffer", "[MASKED]", 3.0, 13);
    bar_stage("severing telemetry & watchdog links", "[SEVERED]", 3.0, 14);
    bar_stage("neutralizing trace countermeasures", "[OFFLINE]", 3.0, 13);
    bar_stage("disabling VANGUARD: AntiBreach", "[DISABLED]", 4.0, 21);

    print_shutdown_logs(80);
    exit(0);
}