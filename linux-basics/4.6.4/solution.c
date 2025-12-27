#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>

static volatile sig_atomic_t running = 1;

void urg_handler(int sig) {
    running = 0;
}

int main() {
    pid_t pid = fork();

    if (pid < 0) exit(1);

    if (pid > 0) {
        printf("%d\n", pid);
        return 0;
    }

    signal(SIGURG, urg_handler);
    setsid();
    chdir("/");
    umask(0);

    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    while (running) {
        pause();
    }

    return 0;
}
