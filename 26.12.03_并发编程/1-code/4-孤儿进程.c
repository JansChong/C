#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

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
/*没有父进程给他收尸*/
int main()
{
    printf("father\n");
    pid_t pid = fork();
    if (pid > 0) // pid>0在父进程中为真，在子进程中为假
    {
        sleep(10);
        printf("parent\n");
        printf("parent pid = %d\n", getpid());
        printf("parent ppid = %d\n", getppid());
        exit(0);
    }
    else if (pid == 0)
    {
        printf("child\n");
        printf("child pid = %d\n", getpid());
        printf("child ppid = %d\n", getppid());
        sleep(20);
        printf("child ppid = %d\n", getppid());
    }
    else
    {
        perror("fork error");
        return -1;
    }
    printf("pid = %d  ppid = %d\n", getpid(), getppid());
    printf("parent end\n");
    return 0;
}