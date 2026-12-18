/* 標準入力から読み込んだ文字列をファイルに書き出すプログラム */
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char* argv[]){
    int i;
    int fd;
    char buf[10];

    i = read(0, buf, 10);

    fd = open(argv[1], O_WRONLY|O_CREAT|O_TRUNC, S_IRUSR|S_IWUSR|S_IRGRP);
    write(fd, buf, i);
    close(fd);

    return 0;
}