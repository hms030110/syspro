#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAXLINE 1024
#define MAXARG 64

void execute_cmd(char *cmd) {
    char *args[MAXARG];
    char *infile = NULL, *outfile = NULL;
    int background = 0;
    int i = 0;

    char *amp = strchr(cmd, '&');
    if (amp != NULL) {
        background = 1;
        *amp = '\0';
    }

    char *token = strtok(cmd, " \t\n");
    while (token != NULL && i < MAXARG - 1) {
        if (strcmp(token, "<") == 0) {
            infile = strtok(NULL, " \t\n");
        } else if (strcmp(token, ">") == 0) {
            outfile = strtok(NULL, " \t\n");
        } else {
            args[i++] = token;
        }
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL;

    if (args[0] == NULL) return;
    if (strcmp(args[0], "exit") == 0) exit(0);

    pid_t pid = fork();
    if (pid == 0) {
        if (infile != NULL) {
            int fd_in = open(infile, O_RDONLY);
            if (fd_in < 0) { perror("open infile"); exit(1); }
            dup2(fd_in, STDIN_FILENO);
            close(fd_in);
        }
        if (outfile != NULL) {
            int fd_out = open(outfile, O_CREAT | O_TRUNC | O_WRONLY, 0660);
            if (fd_out < 0) { perror("open outfile"); exit(1); }
            dup2(fd_out, STDOUT_FILENO);
            close(fd_out);
        }
        execvp(args[0], args);
        perror("execvp failed");
        exit(1);
    } else if (pid > 0) {
        if (!background) {
            waitpid(pid, NULL, 0);
        } else {
            printf("[Background PID: %d]\n", pid);
        }
    } else {
        perror("fork failed");
    }
}

int main() {
    char line[MAXLINE];
    while (1) {
        printf("[shell] ");
        fflush(stdout);
        if (fgets(line, sizeof(line), stdin) == NULL) break;

        char *saveptr;
        char *subcmd = strtok_r(line, ";\n", &saveptr);
        while (subcmd != NULL) {
            execute_cmd(subcmd);
            subcmd = strtok_r(NULL, ";\n", &saveptr);
        }
    }
    return 0;
}
