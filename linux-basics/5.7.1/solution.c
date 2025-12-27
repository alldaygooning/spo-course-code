#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    struct hostent *h;
    int i;

    h = gethostbyname(argv[1]);

    if (h == NULL) return 1;

    for (i = 0; h->h_addr_list[i] != NULL; i++) {
        struct in_addr *addr = (struct in_addr *)h->h_addr_list[i];
        printf("%s\n", inet_ntoa(*addr));
    }

    return 0;
}
