#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

#if 0 

头文件
#include <sys/types.h>
#include <sys/wait.h>

函数原型
    pid_t wait(int *status);
    pid_t waitpid(pid_t pid, int *status, int options);

参数
    status: 存放子进程退出状态
    pid:
        > 0: 等待指定子进程退出
        = 0: 等待任意子进程退出
        < 0: 等待满足条件的子进程退出

#endif

int main()
{
    pid_t pid = fork();
    if (pid > 0)
    {
        printf("parent process\n");
        printf("父进程的pid = %d\n", getpid());
    }
    else if (pid == 0)
    {
        printf("child process\n");
        printf("子进程的pid = %d\n", getpid());
        printf("子进程退出\n");
        sleep(1);
        exit(0);
    }

    int status;
    sleep(5);
    pid_t ret = waitpid(pid, &status, WNOHANG);
    printf("ret = %d\n", ret);
}