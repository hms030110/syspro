#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAXLINE 1024
#define MAXARG 64

int main() {
    char line[MAXLINE];
    char *args[MAXARG];

    while (1) {
        printf("Pls input cmd : ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) break;
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0) continue;
        if (strcmp(line, "exit") == 0) {
            printf("Exit\n");
            break;
        }

        int background = 0;
        int i = 0;
        char *saveptr;
        char *token = strtok_r(line, " \t", &saveptr);

        while (token != NULL && i < MAXARG - 1) {
            if (strcmp(token, "&") == 0) {
                background = 1;
            } else {
                args[i++] = token;
            }
            token = strtok_r(NULL, " \t", &saveptr);
        }
        args[i] = NULL;

        if (args[0] == NULL) continue;

        printf("[%d] Parent process start\n", getpid());
        pid_t pid = fork();

        if (pid == 0) {
            if (background) {
                printf("[%d] child process start\n", getpid());
            }
            execvp(args[0], args);
            perror("execvp error");
            exit(1);
        } else if (pid > 0) {
            if (!background) {
                int status;
                waitpid(pid, &status, 0);
                if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                    printf("SUCCESS\n");
                } else {
                    printf("Parent process end\n");
                }
            } else {
                usleep(100000);
                printf("[%d] child process end %d\nSUCCESS\n", getpid(), pid);
            }
        } else {
            perror("fork error");
        }
    }
    return 0;
}
