#include <stdio.h>
void mainmenu(void);
#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

// Cross-platform sleep function taking milliseconds
void unisleep(int nms) {
#ifdef _WIN32
    Sleep(nms);
#else
    // POSIX nanosleep or usleep handles sub-second delays
    usleep(nms * 1000); 
#endif
}

int main(void){
    mainmenu();
    return 0;
}