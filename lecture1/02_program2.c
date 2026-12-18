/* ファイルから読み込んだ内容を標準出力に出力するプログラム */
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char* argv[]){
    int i;
    int fd;
    char buf[10];

    fd = open(argv[1], 0);
    i = read(fd, buf, 10);
    close(fd);

    write(1, buf, i);

    return 0;
}