#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reader.h"

#define MAX_FILE_SIZE 1024*1024


char* reader_read_file(char* path) {
    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    off_t size = lseek(fd, 0, SEEK_END);
    if (size > MAX_FILE_SIZE) {
        fprintf(stderr, "\nToo large file\n");
        exit(1);
    }

    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("lseek");
        exit(1);
    }

    char* buffer = malloc(size+1);
    memset(buffer, 0, size+1);
    if (!buffer) {
        fprintf(stderr, "\nMalloc error\n");
        exit(1);
    }

    ssize_t total = 0;
    while (total < size) {
        ssize_t got = read(fd, buffer+total, size-total);

        if (got == 0) {
            break;
        }
        if (got == -1) {
            perror("read");
            exit(1);
        }

        total += got;
    }
    
    if (close(fd) == -1) {
        perror("close");
    }

    return buffer;
}