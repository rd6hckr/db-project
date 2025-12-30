#include <stdio.h>

#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include "file.h"
#include "common.h"

int create_db_file(char *filename) {
    int fd = open(filename, O_RDWR);
    if (fd != -1) {
        // File already exists
        close(fd);
        fprintf(stderr, "File %s already exists.\n", filename);
        return STATUS_ERROR;
    }
    
    fd = open(filename, O_RDWR | O_CREAT, 0644 );
    if (fd == -1) {
        perror("Error creating file");
        return STATUS_ERROR;
    }
    return fd;
}

int open_db_file(char *filename) {
    int fd = open(filename, O_RDWR, 0644 );
    if (fd == -1) {
        perror("Error opening file");
        return STATUS_ERROR;
    }
    return fd;
}



