#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <ctype.h>

int main() {
    DIR *dir;
    struct dirent *entry;
    int count = 0;
    int i;

    // Открываем директорию /proc
    dir = opendir("/proc");
    if (dir == NULL) {
        printf("0\n");
        return 1;
    }

    // Читаем все записи в директории
    while ((entry = readdir(dir)) != NULL) {
        // Проверяем, является ли имя записи числом (PID процесса)
        int is_pid = 1;

        for (i = 0; entry->d_name[i] != '\0'; i++) {
            if (!isdigit(entry->d_name[i])) {
                is_pid = 0;
                break;
            }
        }

        if (is_pid && i > 0) { // i > 0 проверяет, что имя не пустое
            char path[256];
            char comm[256];
            FILE *fp;

            // Формируем путь к файлу comm процесса
            snprintf(path, sizeof(path), "/proc/%s/comm", entry->d_name);

            // Открываем файл comm
            fp = fopen(path, "r");
            if (fp != NULL) {
                // Читаем имя процесса
                if (fgets(comm, sizeof(comm), fp) != NULL) {
                    // Убираем символ новой строки в конце
                    comm[strcspn(comm, "\n")] = '\0';

                    // Сравниваем с нужным именем процесса
                    if (strcmp(comm, "genenv") == 0) {
                        count++;
                    }
                }
                fclose(fp);
            }
        }
    }

    closedir(dir);

    // Выводим результат
    printf("%d\n", count);

    return 0;
}
