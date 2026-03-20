#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BUF_SIZE 1024 // 1KB buffer

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    int src_fd = open(argv[1], O_RDONLY);
    if (src_fd < 0) { perror("Error opening source file"); exit(EXIT_FAILURE); }

    // Open/Create destination with rw-r--r-- permissions
    int dest_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd < 0) { perror("Error opening destination file"); close(src_fd); exit(EXIT_FAILURE); }

    char buffer[BUF_SIZE];
    ssize_t bytes_read, bytes_written;

    // Direct read/write system calls
    while ((bytes_read = read(src_fd, buffer, BUF_SIZE)) > 0) {
        bytes_written = write(dest_fd, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("Error writing to file");
            exit(EXIT_FAILURE);
        }
    }

    close(src_fd);
    close(dest_fd);

    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Version 1 (System Calls) execution time: %f seconds\n", time_taken);

    return 0;
}
