#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>

int main() {
    int fd1 = open("in1", O_RDONLY | O_NONBLOCK);
    int fd2 = open("in2", O_RDONLY | O_NONBLOCK);

    if (fd1 <= 0 || fd2 <= 0) return 1;

    int sum = 0;
    char buf[256];
    fd_set readfds;

    while (fd1 > 0 || fd2 > 0) {
        FD_ZERO(&readfds);
        if (fd1 > 0) FD_SET(fd1, &readfds);
        if (fd2 > 0) FD_SET(fd2, &readfds);

        int maxfd = (fd1 > fd2 ? fd1 : fd2) + 1;
        int ready = select(maxfd, &readfds, NULL, NULL, NULL);

        if (ready > 0) {
            if (fd1 > 0 && FD_ISSET(fd1, &readfds)) {
                int bytes = read(fd1, buf, sizeof(buf) - 1);
                if (bytes > 0) {
                    buf[bytes] = '\0';
                    sum += atoi(buf);
                } else {
                    close(fd1);
                    fd1 = 0;
                }
            }

            if (fd2 > 0 && FD_ISSET(fd2, &readfds)) {
                int bytes = read(fd2, buf, sizeof(buf) - 1);
                if (bytes > 0) {
                    buf[bytes] = '\0';
                    sum += atoi(buf);
                } else {
                    close(fd2);
                    fd2 = 0;
                }
            }
        }
    }

    printf("%d\n", sum);
    return 0;
}
