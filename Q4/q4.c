#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

// Global shared variables
pthread_mutex_t file_idx_mutex;
pthread_mutex_t write_mutex;

int current_file_index;
int end_file_index;
char **global_argv;
char *keyword;
FILE *out_file;

// The thread routine
void *search_files(void *arg) {
    while (1) {
        int my_file_idx;

        // 1. Safely grab the index of the next file to process
        pthread_mutex_lock(&file_idx_mutex);
        if (current_file_index > end_file_index) {
            pthread_mutex_unlock(&file_idx_mutex);
            break; // No more files left to process, thread can exit
        }
        my_file_idx = current_file_index++;
        pthread_mutex_unlock(&file_idx_mutex);

        // 2. Process the file
        char *filename = global_argv[my_file_idx];
        FILE *f = fopen(filename, "r");
        int count = 0;

        if (f) {
            // Determine file size to allocate exact buffer
            fseek(f, 0, SEEK_END);
            long fsize = ftell(f);
            fseek(f, 0, SEEK_SET);

            if (fsize > 0) {
                char *buffer = malloc(fsize + 1);
                if (buffer) {
                    // Use fread as requested by the rubric
                    fread(buffer, 1, fsize, f);
                    buffer[fsize] = '\0'; // Null-terminate for string functions

                    // Count keyword occurrences using strstr
                    char *ptr = buffer;
                    int keyword_len = strlen(keyword);
                    while ((ptr = strstr(ptr, keyword)) != NULL) {
                        count++;
                        ptr += keyword_len; // Move pointer forward to avoid infinite loop
                    }
                    free(buffer);
                }
            }
            fclose(f);
        } else {
            printf("Warning: Could not open %s\n", filename);
            continue;
        }

        // 3. Safely write the result to the shared output file
        pthread_mutex_lock(&write_mutex);
        fprintf(out_file, "File: %s | Occurrences of '%s': %d\n", filename, keyword, count);
        fflush(out_file); // Flush immediately to ensure data is written
        pthread_mutex_unlock(&write_mutex);
    }
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    // Validate execution format: ./search keyword output.txt file1.txt ... <num_threads>
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <keyword> <output.txt> <file1.txt> ... <number_of_threads>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    keyword = argv[1];
    char *out_filename = argv[2];
    int num_threads = atoi(argv[argc - 1]);
    
    if (num_threads <= 0) {
        fprintf(stderr, "Number of threads must be at least 1.\n");
        exit(EXIT_FAILURE);
    }

    // Set up the shared global states
    current_file_index = 3;         // The first input file is at argv[3]
    end_file_index = argc - 2;      // The last input file is right before <num_threads>
    global_argv = argv;

    out_file = fopen(out_filename, "w");
    if (!out_file) {
        perror("Failed to open output file");
        exit(EXIT_FAILURE);
    }

    // Initialize mutexes
    pthread_mutex_init(&file_idx_mutex, NULL);
    pthread_mutex_init(&write_mutex, NULL);

    pthread_t *threads = malloc(num_threads * sizeof(pthread_t));

    // Start execution timer
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    // Spawn the threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, search_files, NULL);
    }

    // Wait for all threads to complete
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // End execution timer
    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Search completed using %d threads in %f seconds.\n", num_threads, time_taken);
    printf("Results safely synchronized and written to %s\n", out_filename);

    // Clean up
    fclose(out_file);
    pthread_mutex_destroy(&file_idx_mutex);
    pthread_mutex_destroy(&write_mutex);
    free(threads);

    return 0;
}
