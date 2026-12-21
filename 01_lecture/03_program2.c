/* ファイルから読み込んだ内容を標準出力に出力するプログラム */
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char* argv[]){
    int i = 10;
    int j;
    int fd;
    char buf[10];

    /* read file */
    fd = open(argv[1], 0);
    if(fd < 0){
        printf("open failed\n");
        return 1;
    }

    while(i == 10){
        i = read(fd, buf, 10);
        if(i < 0){
            printf("read failed\n");
            return 1;
        }

        j = write(1, buf, i);
        if(j < 0){
            printf("write failed\n");
            return 1;
        }
    }

    close(fd);

    return 0;
}