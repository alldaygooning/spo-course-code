#include <stdio.h>

int main(int argc, char *argv[]) {
    int pid;

    // Получаем PID из аргумента командной строки
    sscanf(argv[1], "%d", &pid);

    // Выводим цепочку процессов до init (PID = 1)
    while (pid > 0) {
        printf("%d\n", pid);

        if (pid == 1) break;

        // Читаем PPID из /proc/[pid]/stat
        char path[32];
        FILE *f;
        int ppid;

        sprintf(path, "/proc/%d/stat", pid);
        f = fopen(path, "r");
        fscanf(f, "%*d %*s %*c %d", &ppid);
        fclose(f);

        pid = ppid;
    }

    return 0;
}
