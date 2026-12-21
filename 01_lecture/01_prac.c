#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(){
    int fd;
    char buf[10];
    fd = open("data", 0);
    read(fd, buf, 10);
    close(fd);

    return 0;
}