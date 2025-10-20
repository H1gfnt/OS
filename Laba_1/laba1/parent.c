#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

const int READ_END = 0;
const int WRITE_END = 1;

int main() {
    int pipe1[2];
    int pipe2[2];
    int pipe_child[2];
    
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1 || pipe(pipe_child) == -1) {
        write(STDERR_FILENO, "Pipe creation failed.\n", 21);
        exit(EXIT_FAILURE);
    }
    
    pid_t pid1 = fork();
    if (pid1 == -1) {
        write(STDERR_FILENO, "Fork failed.\n", 12);
        exit(EXIT_FAILURE);
    }
    
    if (pid1 == 0) {
        close(pipe1[WRITE_END]);
        close(pipe2[READ_END]);
        close(pipe2[WRITE_END]);
        close(pipe_child[READ_END]);
        
        dup2(pipe1[READ_END], STDIN_FILENO);
        close(pipe1[READ_END]);
        
        dup2(pipe_child[WRITE_END], STDOUT_FILENO);
        close(pipe_child[WRITE_END]);
        
        execl("./child1", "child1", NULL);
        write(STDERR_FILENO, "execl child1 failed\n", 20);
        exit(EXIT_FAILURE);
    }
    
    pid_t pid2 = fork();
    if (pid2 == -1) {
        write(STDERR_FILENO, "Fork failed\n", 12);
        exit(EXIT_FAILURE);
    }
    
    if (pid2 == 0) {
        close(pipe1[READ_END]);
        close(pipe1[WRITE_END]);
        close(pipe2[READ_END]);
        close(pipe_child[WRITE_END]);
        
        dup2(pipe_child[READ_END], STDIN_FILENO);
        close(pipe_child[READ_END]);
        
        dup2(pipe2[WRITE_END], STDOUT_FILENO);
        close(pipe2[WRITE_END]);
        
        execl("./child2", "child2", NULL);
        write(STDERR_FILENO, "execl child2 failed\n", 20);
        exit(EXIT_FAILURE);
    }
    
    close(pipe1[READ_END]);
    close(pipe2[WRITE_END]);
    close(pipe_child[READ_END]);
    close(pipe_child[WRITE_END]);
    
    char buffer[1024];
    ssize_t bytes_read;
    
    while ((bytes_read = read(STDIN_FILENO, buffer, sizeof(buffer))) > 0) {
        write(pipe1[WRITE_END], buffer, bytes_read);
        
        ssize_t result_bytes = read(pipe2[READ_END], buffer, sizeof(buffer));
        if (result_bytes > 0) {
            write(STDOUT_FILENO, "Result: ", 8);
            write(STDOUT_FILENO, buffer, result_bytes);
        }
    }
    
    close(pipe1[WRITE_END]);
    close(pipe2[READ_END]);
    
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    
    return 0;
}
