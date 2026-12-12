#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    for (;;) {
        printf("> ");

        char *line = NULL;
        size_t len;
        ssize_t nread = getline(&line, &len, stdin);
        if (nread == -1) {
            perror("nread");
            free(line);
            exit(EXIT_FAILURE);
        }
        // empty input
        if (nread == 1) {
            free(line);
            continue;
        }
        line[nread-1] = '\0';

        const char *delim = " \t";
        char *argvec[128];
        int i = 0;
        char *tok = strtok(line, delim);
        while (tok != NULL && i < 127) {
            argvec[i++] = tok;
            tok = strtok(NULL, delim);
        }
        argvec[i] = NULL;

        if (strcmp(argvec[0], "exit") == 0) {
            break;
        }

        if (strcmp(argvec[0], "cd") == 0) {
            if (chdir(argvec[1]) == -1) {
                perror("chdir");
                free(line);
                exit(EXIT_FAILURE);
            }
            continue;
        }

        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            free(line);
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            // child
            execvp(argvec[0], argvec);
            perror("execvp");
            free(line);
            _exit(EXIT_FAILURE);
        } else {
            // parent - wait for child to finish
            if (waitpid(pid, NULL, 0) == -1) {
                perror("execvp");
                free(line);
                exit(EXIT_FAILURE);
            } 
        }

        free(line);
    }

    return EXIT_SUCCESS;
}
