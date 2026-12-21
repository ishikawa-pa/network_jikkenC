/* ファイルから読み込んだ内容を標準出力に出力するプログラム */
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char* argv[]){
    int i, j;
    int fd;
    char buf[10];

	if(argc < 2){
		fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
		return 1;
	}

    /* read file */
    fd = open(argv[1], 0);
    if(fd < 0){
        fprintf(stderr, "open failed\n");
        return 1;
    }

    while(1){
        i = read(fd, buf, 10);

		if(i == 0){
			break;
		}else if(i < 0){
            fprintf(stderr, "read failed\n");
			close(fd);
            return 1;
        }

        j = write(1, buf, i);
        if(j < 0){
            fprintf(stderr, "write failed\n");
			close(fd);
            return 1;
        }
    }

    close(fd);

    return 0;
}
