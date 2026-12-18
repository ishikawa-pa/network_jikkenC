/* 標準入力から読み込んだ内容を標準出力に出力するプログラム */
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char* argv[]){
    int i;
    char buf[10];

    i = read(0, buf, 10);

    write(1, buf, i);

    return 0;
}