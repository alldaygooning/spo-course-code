#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <library> <function> <argument>\n", argv[0]);
        return 1;
    }

    const char *library_name = argv[1];
    const char *function_name = argv[2];
    int argument = atoi(argv[3]);

    // Загружаем динамическую библиотеку
    void *handle = dlopen(library_name, RTLD_LAZY);
    if (!handle) {
        fprintf(stderr, "Error loading library: %s\n", dlerror());
        return 1;
    }

    // Получаем указатель на функцию
    int (*func)(int) = (int (*)(int))dlsym(handle, function_name);
    if (!func) {
        fprintf(stderr, "Error loading function: %s\n", dlerror());
        dlclose(handle);
        return 1;
    }

    // Вызываем функцию и выводим результат
    int result = func(argument);
    printf("%d\n", result);

    // Закрываем библиотеку
    dlclose(handle);
    return 0;
}
