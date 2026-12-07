#include <stdio.h>
#include <unistd.h>

#if 0

头文件：
#include <unistd.h>

函数原型：
    pid_t fork(void);

函数功能：创建子进程
函数返回值：
    成功：返回子进程的PID给父进程，返回0给子进程
    失败：返回-1给父进程，不创建子进程，同时设置errno

#endif

int main()
{
    printf("parent start\n");
    // 创建子进程
    pid_t pid = fork();
    if (pid == -1)
    {
        perror("fork error");
        return -1;
    }
    else if (pid == 0)
    {
        // 子进程的专属代码块
        printf("child start\n");
    }
    else
    {
        // 父进程的专属代码块
        printf("parent\n");
        printf("child pid = %d\n", pid);
        while (1)
        {
        }
    }
}