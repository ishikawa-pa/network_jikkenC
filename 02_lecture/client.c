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
    int i, j, k;
    char buf[100];
    char msg[] = "GET /index.html\r\n";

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

    sfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if(sfd == -1){
        perror("socket error ");
        freeaddrinfo(res);
        return 1;
    }

    if(connect(sfd, res->ai_addr, res->ai_addrlen) == -1){
        perror("connect error ");
        freeaddrinfo(res);
        close(sfd);
        return 1;
    }

    freeaddrinfo(res);

    i = send(sfd, msg, sizeof(msg)-1, 0); /* int sockfd, const void *buf, size_t len, int flags */
    if(i == -1){
        perror("send error ");
        close(sfd);
        return 1;
    }


	while(1){
		j = recv(sfd, buf, sizeof(buf)-1, 0); /* int sockfd, void *buf, size_t len, int flags */
		if(j == 0){
			break;
		}else if(j == -1){
			perror("recv error ");
			close(sfd);
			return 1;
		}
		k = write(1, buf, j);
		if(k < 0){
            fprintf(stderr, "write failed\n");
            return 1;
		}
	}

    close(sfd);
    return 0;
}
