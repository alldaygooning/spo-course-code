#include <stdio.h>
#include <dirent.h>
#include <string.h>

int count_processes(int pid) {
    int count = 1;
    DIR *dir;
    struct dirent *entry;
    char path[256];

    dir = opendir("/proc");
    if (!dir) return 0;

    while ((entry = readdir(dir))) {
        // Проверяем, является ли имя директории числом (PID)
        if (entry->d_type == DT_DIR && strspn(entry->d_name, "0123456789") == strlen(entry->d_name)) {
            int current_pid;
            sscanf(entry->d_name, "%d", &current_pid);

            // Читаем PPID этого процесса
            if (current_pid > 0) {
                sprintf(path, "/proc/%s/stat", entry->d_name);
                FILE *f = fopen(path, "r");
                if (f) {
                    int ppid;
                    fscanf(f, "%*d %*s %*c %d", &ppid);
                    fclose(f);

                    // Если родитель - наш процесс, считаем его потомков рекурсивно
                    if (ppid == pid) {
                        count += count_processes(current_pid);
                    }
                }
            }
        }
    }

    closedir(dir);
    return count;
}

int main(int argc, char *argv[]) {
    int pid;
    sscanf(argv[1], "%d", &pid);
    printf("%d\n", count_processes(pid));
    return 0;
}
