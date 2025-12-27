#include <stdio.h>

int main() {
    FILE *f = fopen("/proc/self/stat", "r");
    int pid, ppid;

    fscanf(f, "%*d %*s %*c %d", &ppid);
    printf("%d\n", ppid);

    fclose(f);
    return 0;
}
