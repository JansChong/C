#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int num = 100;

int main()
{
    pid_t pid = fork();
    if (pid > 0)
    {
        while (1)
        {
            // 父进程
            printf("父进程：num = %d\n", num);
            sleep(1);
        }
    }
    else if (pid == 0)
    {
        while (1)
        {
            // 子进程
            num = 200;
            printf("子进程：num = %d\n", num);
            sleep(1);
        }
    }
    else
    {
        perror("fork");
        exit(1);
    }

    return 0;
}