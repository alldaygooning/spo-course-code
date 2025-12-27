#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int comp(const void *a, const void *b) {
    char x = *((char*)a);
    char y = *((char*)b);
    if (x < y) return 1;
    if (x > y) return -1;
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) return 1;

    int port = atoi(argv[1]);
    int server_fd, client_fd;
    struct sockaddr_in addr;
    int opt = 1;
    socklen_t addrlen = sizeof(addr);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) return 1;

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 3) < 0) {
        close(server_fd);
        return 1;
    }

    while (1) {
        if ((client_fd = accept(server_fd, (struct sockaddr*)&addr, &addrlen)) < 0) continue;

        int exit_flag = 0;

        while (!exit_flag) {
            char buf[1024];
            int total = 0;
            int null_found = 0;

            while (total < (int)sizeof(buf) - 1) {
                int n = read(client_fd, buf + total, 1);
                if (n <= 0) {
                    exit_flag = 1;
                    break;
                }

                if (buf[total] == '\0') {
                    null_found = 1;
                    total++;
                    break;
                }
                total++;
            }

            if (!null_found) buf[total] = '\0';

            if (strcmp(buf, "OFF") == 0) {
                close(client_fd);
                close(server_fd);
                return 0;
            }

            int len = strlen(buf);
            if (len > 0) qsort(buf, len, 1, comp);

            write(client_fd, buf, len + 1);
        }

        close(client_fd);
    }

    close(server_fd);
    return 0;
}
