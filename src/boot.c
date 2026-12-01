#include <stdio.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define GREEN "\033[1;32m"
#define RESET "\033[0m"
#define CLEAR "\033[2J\033[3J\033[H" // ansi sequence to clear terminals

#define KERNEL_VERSION "5.8.0-53-generic"

// Turns on ANSI color support. Linux and macOS have it already.
// Windows needs it switched on explicitly.
static void enable_ansi(void){
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)){
        SetConsoleMode(h, mode | 0x0004);   // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    }
#endif
}

// Standard-C delay cuz sleep/delay no crossfunction windows vs macos+ubuntu
static void wait_ms(int ms){
    clock_t end = clock() + (clock_t)ms * CLOCKS_PER_SEC / 1000;
    while (clock() < end){
    }
}

// Line i is printed, then the program waits boot_delay[i] ms.
// Keep both arrays the same length and in the same order.
static const char *boot_text[] = {
    /*"Linux version 5.8.0-53-generic (buildd@root-breach) (gcc 13.2.0) #1-Ubuntu SMP PREEMPT_DYNAMIC",
    "Command line: BOOT_IMAGE=/boot/vmlinuz-5.8.0-53-generic root=UUID=rb-7f31 ro nomodeset",
    "KERNEL supported cpus:",
    "  Intel GenuineIntel",
    "  AMD AuthenticAMD",
    "BIOS-provided physical RAM map:",
    "BIOS-e820: [mem 0x0000000000000000-0x000000000009efff] usable",
    "BIOS-e820: [mem 0x000000000009f000-0x00000000000fffff] reserved",
    "BIOS-e820: [mem 0x0000000000100000-0x000000007fffffff] usable",
    "NX (Execute Disable) protection: active",
    "e820: extended physical RAM map:",
    "init_memory_mapping: [mem 0x00000000-0x7fffffff]",
    "smpboot: Allowing 8 CPUs, 0 hotplug CPUs",
    "smpboot: Total of 8 processors activated (56000.00 BogoMIPS)",
    "CPU: Intel(R) Core(TM) i7-13700H",
    "ACPI: Core revision 20230711",
    "ACPI: _OSC evaluated for PCI root",
    "pci 0000:00:00.0: [8086:4601] host bridge",
    "pci 0000:01:00.0: [10de:28a1] NVIDIA graphics controller",
    "pci 0000:02:00.0: [8086:7a60] PCI bridge",
    "usb 1-1: new high-speed USB device number 2 using xhci_hcd",
    "SCSI subsystem initialized",
    "libata version 3.30 loaded.",
    "nvme nvme0: pci function detected",
    "nvme nvme0: 512 GB NVMe SSD detected",
    "input: USB Keyboard as /devices/virtual/input/input0",
    "EXT4-fs (nvme0n1p2): mounted filesystem with ordered data mode",
    "VFS: Mounted root (ext4 filesystem) readonly on device 259:2.",
    "Freeing unused kernel image (initmem) memory: 2048K",
    "Write protecting the kernel read-only data: 20480k",

    "[  OK  ] Started Show Plymouth Boot Screen.",
    "[  OK  ] Started Forward Password Requests to Plymouth Directory Watch.",
    "[  OK  ] Reached target Local Encrypted Volumes.",
    "[  OK  ] Found device /dev/nvme0n1p2.",
    "[  OK  ] Started File System Check Daemon to report status.",

    "         Mounting /boot/efi...",
    "[  OK  ] Mounted /boot/efi.",
    "[  OK  ] Reached target Local File Systems.",

    "         Starting Load/Save RF Kill Switch Status...",
    "[  OK  ] Listening on Load/Save RF Kill Switch Status /dev/rfkill Watch.",

    "         Starting Load AppArmor profiles...",
    "[  OK  ] Started Load AppArmor profiles.",

    "         Starting Set console font and keymap...",
    "[  OK  ] Started Set console font and keymap.",

    "         Starting Network Manager...",
    "[  OK  ] Started Network Manager.",

    "         Starting OpenSSH server daemon...",
    "[  OK  ] Started OpenSSH server daemon.",

    "[  OK  ] Reached target Multi-User System.", */
    "type 'help' for a list of commands"
};

static const int boot_delay[] = {
    180, 100, 70, 50, 50, 90, 40, 40, 40, 70,
    60, 80, 100, 120, 100, 70, 70, 60, 60, 60,
    80, 50, 50, 80, 80, 60, 100, 100, 60, 60,

    180, 100, 100, 100, 120,

    100, 150, 100,

    100, 150,

    100, 150,

    100, 150,

    150, 250,

    150, 250,

    300
};

void run_boot(void){
    enable_ansi();

    // clears terminal
    printf(CLEAR);
    fflush(stdout);

    // prints kernel version
    printf("[DEBUG: ADD BOOT TEXT BEFORE RELEASE] Loading Linux version %s ...\n", KERNEL_VERSION);
    fflush(stdout);
    //wait_ms(300);

    //printf("Loading initial ramdisk ...\n");
    //fflush(stdout);
    //wait_ms(4000);   // the 4 second pause before the kernel text

    int count = (int)(sizeof(boot_text) / sizeof(boot_text[0]));

    for (int i = 0; i < count; i++){
        const char *line = boot_text[i];

        if (strncmp(line, "[  OK  ]", 8) == 0){
            // the whole line is green
            printf(GREEN "%s" RESET "\n", line);
        } else {
            printf("%s\n", line);
        }

        fflush(stdout);
        wait_ms(boot_delay[i]);
    }

    printf("\n");
}