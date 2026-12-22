#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

int exit_with_error();

int main(int argc, char* argv[]){
    struct addrinfo hints, *res;
    int s, sfd;
    int err = 0;
    int i, j;
    char buf[100];
    char *msg[] = "GET /index.html\r\n";

	if(argc < 3){
		fprintf(stderr, "Usage: %s <host_name> <port_number>\n", argv[0]);
		return 1;
	}

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET; /* IPv4 */
    hints.ai_socktype = SOCK_STREAM; /* TCP */

    s = getaddrinfo(argv[1], argv[2], &hints, &res); /* gai_strerror()にsを渡すため必要 */
    if(s != 0){
        fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(s));
        return 1;
    }

    err = 0;
    sfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if(sfd == -1){
        err = errno;
        perror("socket error ");
        freeaddrinfo(res);
        return 1;
    }

    err = 0;
    if(connect(sfd, res->ai_addr, res->ai_addrlen) == -1){
        err = errno;
        perror("connect error ");
        freeaddrinfo(res);
        return 1;
    }

    freeaddrinfo(res);

    err = 0;
    i = send(sfd, msg, , 0); /* int sockfd, const void *buf, size_t len, int flags */
    if(i == -1){
        err = errno;
        perror("send error ");
        return 1;
    }

    err = 0;
    j = recv(sfd, buf, sizeof(buf)-1, 0); /* int sockfd, void *buf, size_t len, int flags */
    if(j == -1){
        err = errno;
        perror("recv error ");
        return 1;
    }

    close(sfd);
    return 0;
}
