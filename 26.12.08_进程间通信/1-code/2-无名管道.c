#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

#if 0
头文件：
#include <unistd.h>

函数原型：
int pipe(int pipefd[2]);

函数功能：创建一个无名管道
函数参数：pipefd[0]为读端，pipefd[1]为写端
函数返回值：成功返回0，失败返回-1
#endif

int main()
{
    // 创建管道文件
    int pipefd[2];
    if (pipe(pipefd) == -1)
    {
        perror("pipe error");
        return -1;
    }

    // 创建一个子进程
    pid_t pid = fork();
    if (pid > 0)
    {
        // 父进程写数据
        char buf[100] = {0};
        close(pipefd[0]); // 关闭读端
        while (1)
        {
            bzero(buf, 100);
            printf("父进程输入：");
            scanf("%s", buf);
            write(pipefd[1], buf, strlen(buf));
            if (strcmp(buf, "exit") == 0)
            {
                break;
            }
            usleep(100);
        }
        wait(NULL);
        exit(0);
    }
    else if (pid == 0)
    {
        // 子进程读取
        close(pipefd[1]); // 关闭写端
        char buf[100] = {0};
        while (1)
        {
            bzero(buf, 100);
            printf("子进程读取:");
            read(pipefd[0], buf, 100);
            printf("buf = %s\n", buf);
            if (strcmp(buf, "exit") == 0)
            {
                break;
            }
        }
        exit(0);
    }
    else
    {
        perror("fork error");
        return -1;
    }

    return 0;
}