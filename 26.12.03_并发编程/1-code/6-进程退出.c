#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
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


头文件：
#include <sys/types.h>
#include <sys/wait.h>

函数原型：
    pid_t wait(int *status);

函数功能：回收子进程
函数参数：status：用于保存子进程的退出状态
函数返回值：
    成功：返回子进程的PID
    失败：返回-1，同时设置errno

#endif
/*没有父进程给他收尸*/
int main()
{

    pid_t pid = fork();
    if (pid > 0) // pid>0在父进程中为真，在子进程中为假
    {

        // printf("parent\n");
        // printf("parent pid = %d\n", getpid());
        // printf("parent ppid = %d\n", getppid());
        // int cnt = 0;
        // while (1)
        // {
        //     printf("搬砖\n");
        //     sleep(1);
        //     cnt++;
        //     if (cnt == 5)
        //     {
        //         printf("准备给子进程收尸\n");
        //         wait(NULL);
        //         printf("已经收尸完毕\n");
        //     }
        // }
    }
    else if (pid == 0)
    {
        printf("child\n");
        printf("child pid = %d\n", getpid());
        printf("child ppid = %d\n", getppid());
        int cnt = 5;
        while (cnt)
        {
            printf("睡觉\n");
            sleep(1);
            // cnt--;
        }
        exit(10);
        printf("child end\n");
    }
    else
    {
        perror("fork error");
        return -1;
    }
    printf("pid = %d  ppid = %d\n", getpid(), getppid());
    int status;
    wait(&status);
    if (WIFEXITED(status)) // 判断子进程是否正常退出
    {
        printf("子进程是正常退出\n");
        printf("子进程的退出码是%d\n", WEXITSTATUS(status)); // 获取子进程的退出码
    }

    if (WIFSIGNALED(status)) // 判断子进程是否异常退出
    {
        printf("子进程是异常退出\n");
        printf("子进程的退出信号是%d\n", WTERMSIG(status)); // 获取子进程的退出信号
    }

    printf("parent end\n");
    return 0;
}
