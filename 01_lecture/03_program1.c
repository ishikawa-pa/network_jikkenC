/* 標準入力から読み込んだ文字列をファイルに書き出すプログラム */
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

    /* write file */
    fd = open(argv[1], O_WRONLY|O_CREAT|O_TRUNC, S_IRUSR|S_IWUSR);
    if(fd < 0){
        printf("open failed\n");
        return 1;
    }

    while(i == 10){
        i = read(0, buf, 10);
        
        if(i < 0){
            printf("read failed\n");
            return 1;
        }

        j = write(fd, buf, i);
        if(j < 0){
            printf("write failed\n");
            return 1;
        }
    }

    close(fd);

    return 0;
}