#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(int argc, char const *argv[])
{

    // 子进程1
    pid_t pid1 = fork();
    if (pid1 == 0)
    {
        int i = 0;
        while (1)
        {
            printf("i = %d\n", i++);
        }
    }

    // 子进程2
    pid_t pid2 = fork();
    if (pid2 == 0)
    {
        int j = 0;
        while (1)
        {
            printf("j = %d\n", j++);
        }
    }

    // 父进程
    int k = 0;
    while (1)
    {
        printf("k = %d\n", k++);
    }
}