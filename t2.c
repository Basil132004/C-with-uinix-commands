#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int pipefd[2];
    pid_t pid1, pid2;
    int input_fd, output_fd;

  
    input_fd = open("input.txt", O_RDONLY);
    if (input_fd < 0) {
        perror("open input.txt");
        exit(EXIT_FAILURE);
    }

    
    output_fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (output_fd < 0) {
        perror("open output.txt");
        exit(EXIT_FAILURE);
    }

    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    
    pid1 = fork();
    if (pid1 < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid1 == 0) {
        
        dup2(input_fd, STDIN_FILENO);
        close(input_fd);

        
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[0]);
        close(pipefd[1]);

       
        execlp("grep", "grep", "m", (char *)NULL);
        perror("execlp grep");
        exit(EXIT_FAILURE);
    }

    
    pid2 = fork();
    if (pid2 < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if (pid2 == 0) {
        
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        close(pipefd[1]);

        
        dup2(output_fd, STDOUT_FILENO);
        close(output_fd);

        
        execlp("sort", "sort", (char *)NULL);
        perror("execlp sort");
        exit(EXIT_FAILURE);
    }

    
    close(input_fd);
    close(output_fd);
    close(pipefd[0]);
    close(pipefd[1]);

  
    wait(NULL);
    wait(NULL);

    return 0;
}
