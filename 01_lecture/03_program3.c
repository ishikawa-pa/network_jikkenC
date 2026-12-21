/* 標準入力から読み込んだ内容を標準出力に出力するプログラム */
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char* argv[]){
    int i, j;
    char buf[10];

    while(1){
        i = read(0, buf, 10);
		if(i == 0){
			break;
		}else if(i < 0){
            fprintf(stderr, "read failed\n");
            return 1;
        }

        j = write(1, buf, i);
        if(j < 0){
            fprintf(stderr, "write failed\n");
            return 1;
        }
    }

    return 0;
}
