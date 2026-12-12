#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>

#include <arpa/inet.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>


int main(int argc, char **argv) {
    int sockfd, n;
    char sendline[1024], recvline[sizeof(sendline) + 1];
    struct sockaddr_in servaddr;

    if (argc != 3) {
        printf("usage: client <IPaddress of server> <Server Port>\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    // Порт
    servaddr.sin_port = htons(atoi(argv[2]));

    // Адрес
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) < 0) {
        perror("inet_pton problem");
        exit(1);
    }
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket problem");
        exit(1);
    }

    write(1, "Enter string\n", 13);

    while ((n = read(0, sendline, sizeof(sendline))) > 0) {
        if (sendto(sockfd, sendline, n, 0, (struct sockaddr *)&servaddr, sizeof(struct sockaddr_in)) == -1) {
            perror("sendto problem");
            exit(1);
        }

        if (recvfrom(sockfd, recvline, sizeof(recvline), 0, NULL, NULL) == -1) {
            perror("recvfrom problem");
            exit(1);
        }

        printf("REPLY FROM SERVER= %s\n", recvline);
    }
    close(sockfd);
}
