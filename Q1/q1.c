#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

int main() {
    int pipe1[2]; // Pipe between Child 1 (ps) and Child 2 (grep)
    int pipe2[2]; // Pipe between Child 2 (grep) and Parent

    // Create the pipes
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("Failed to create pipes");
        exit(EXIT_FAILURE);
    }

    // --- First Child Process (ps aux) ---
    pid_t pid1 = fork();
    if (pid1 < 0) { perror("Fork 1 failed"); exit(EXIT_FAILURE); }
    
    if (pid1 == 0) {
        // Redirect standard output to pipe1 write end
        dup2(pipe1[1], STDOUT_FILENO);
        
        // Close all unused pipe ends to prevent hanging
        close(pipe1[0]); close(pipe1[1]);
        close(pipe2[0]); close(pipe2[1]);
        
        char *args[] = {"ps", "aux", NULL};
        execvp(args[0], args);
        perror("execvp ps failed");
        exit(EXIT_FAILURE);
    }

    // --- Second Child Process (grep root) ---
    pid_t pid2 = fork();
    if (pid2 < 0) { perror("Fork 2 failed"); exit(EXIT_FAILURE); }
    
    if (pid2 == 0) {
        // Redirect standard input from pipe1 read end
        dup2(pipe1[0], STDIN_FILENO);
        // Redirect standard output to pipe2 write end
        dup2(pipe2[1], STDOUT_FILENO);
        
        // Close all unused pipe ends
        close(pipe1[0]); close(pipe1[1]);
        close(pipe2[0]); close(pipe2[1]);
        
        char *args[] = {"grep", "root", NULL};
        execvp(args[0], args);
        perror("execvp grep failed");
        exit(EXIT_FAILURE);
    }

    // --- Parent Process ---
    // Close unused pipe ends (Parent only reads from pipe2)
    close(pipe1[0]); close(pipe1[1]);
    close(pipe2[1]); 

    // 1. Capture output into a file
    FILE *file = fopen("q1_output.txt", "w");
    if (!file) {
        perror("Failed to open file for writing");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    ssize_t bytes_read;
    // Read from Child 2 and write to file
    while ((bytes_read = read(pipe2[0], buffer, sizeof(buffer) - 1)) > 0) {
        fwrite(buffer, 1, bytes_read, file);
    }
    fclose(file);
    close(pipe2[0]);

    // Wait for children to finish
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    // 2. Read and display part of the output (First 5 lines)
    printf("--- First 5 lines of captured output ---\n");
    file = fopen("q1_output.txt", "r");
    if (file) {
        int lines = 0;
        while (fgets(buffer, sizeof(buffer), file) && lines < 5) {
            printf("%s", buffer);
            lines++;
        }
        fclose(file);
    }

    return 0;
}
