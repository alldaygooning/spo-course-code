#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        return 1;
    }

    char command[256];
    snprintf(command, sizeof(command), "./%s %s", argv[1], argv[2]);

    FILE *pipe = popen(command, "r");
    if (!pipe) {
        return 1;
    }

    int count = 0;
    int c;
    while ((c = fgetc(pipe)) != EOF) {
        if (c == '0') {
            count++;
        }
    }

    pclose(pipe);
    printf("%d\n", count);

    return 0;
}
