#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t sigusr1_count = 0;
volatile sig_atomic_t sigusr2_count = 0;
volatile sig_atomic_t sigterm_received = 0;

void handle_sigusr1(int sig) {
    (void)sig;
    sigusr1_count++;
}

void handle_sigusr2(int sig) {
    (void)sig;
    sigusr2_count++;
}

void handle_sigterm(int sig) {
    (void)sig;
    sigterm_received = 1;
}

int main() {
    struct sigaction sa_usr1, sa_usr2, sa_term;

    sa_usr1.sa_handler = handle_sigusr1;
    sigemptyset(&sa_usr1.sa_mask);
    sa_usr1.sa_flags = 0;

    sa_usr2.sa_handler = handle_sigusr2;
    sigemptyset(&sa_usr2.sa_mask);
    sa_usr2.sa_flags = 0;

    sa_term.sa_handler = handle_sigterm;
    sigemptyset(&sa_term.sa_mask);
    sa_term.sa_flags = 0;

    sigaction(SIGUSR1, &sa_usr1, NULL);
    sigaction(SIGUSR2, &sa_usr2, NULL);
    sigaction(SIGTERM, &sa_term, NULL);

    while (!sigterm_received) {
        pause();
    }

    printf("%d %d\n", sigusr1_count, sigusr2_count);
    fflush(stdout);

    return 0;
}
