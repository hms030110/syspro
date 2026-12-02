#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

typedef void (*sighandler_t)(int);

sighandler_t my_signal(int signo, sighandler_t func)
{
    struct sigaction newact, oldact;

    newact.sa_handler = func;
    sigemptyset(&newact.sa_mask);
    newact.sa_flags = 0;

    if (sigaction(signo, &newact, &oldact) < 0)
        return SIG_ERR;

    return oldact.sa_handler;
}

void alarmHandler(int signo)
{
    printf("Wake up\n");
    exit(0);
}

int main()
{
    my_signal(SIGALRM, alarmHandler);
    alarm(5);
    short i = 0;
    while (1) {
        sleep(1);
        i++;
        printf("%d second\n", i);
    }
    printf("end\n");
}
