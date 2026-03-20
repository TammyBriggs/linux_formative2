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

    FILE *src_file = fopen(argv[1], "rb");
    if (!src_file) { perror("Error opening source file"); exit(EXIT_FAILURE); }

    FILE *dest_file = fopen(argv[2], "wb");
    if (!dest_file) { perror("Error opening destination file"); fclose(src_file); exit(EXIT_FAILURE); }

    char buffer[BUF_SIZE];
    size_t bytes_read;

    // Buffered standard I/O
    while ((bytes_read = fread(buffer, 1, BUF_SIZE, src_file)) > 0) {
        if (fwrite(buffer, 1, bytes_read, dest_file) != bytes_read) {
            perror("Error writing to file");
            exit(EXIT_FAILURE);
        }
    }

    fclose(src_file);
    fclose(dest_file);

    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Version 2 (Standard I/O) execution time: %f seconds\n", time_taken);

    return 0;
}
