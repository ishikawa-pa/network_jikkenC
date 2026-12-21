/* 標準入力から読み込んだ文字列をファイルに書き出すプログラム */
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>


/* TODO:  man 3 strlen を参照 */
int main(int argc, char* argv[]){
    int i, j;
    int fd;
    char buf[10];

	if(argc < 2){
		fprintf(stderr, "Usage: %s <output_file>\n", argv[0]);
		return 1;
	}
	
    /* write file */
    fd = open(argv[1], O_WRONLY|O_CREAT|O_TRUNC, S_IRUSR|S_IWUSR);
    if(fd < 0){
        fprintf(stderr, "open failed\n");
        return 1;
    }

    while(1){
        i = read(0, buf, 10);
		if(i == 0){
			break;
		}else if(i < 0){
            fprintf(stderr, "read failed\n");
			close(fd);
            return 1;
        }

        j = write(fd, buf, i);
        if(j < 0){
            fprintf(stderr, "write failed\n");
			close(fd);
            return 1;
        }
    }

    close(fd);

    return 0;
}
