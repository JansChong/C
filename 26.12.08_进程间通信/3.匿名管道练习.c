#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <sys/wait.h>

int main(int argc, char const *argv[])
{

    // 1. 创建管道文件
    int pipefd[2];
    if (pipe(pipefd) == -1)
    {
        perror("pipe");
        return -1;
    }

    // 2. 创建子进程
    pid_t pid = fork();

    // 父进程
    if (pid > 0)
    {
        close(pipefd[0]); // 关闭读端

        char buf[1024] = {0};

        // 循环写入数据
        while (1)
        {
            bzero(buf, sizeof(buf));
            printf("父进程写入数据:");
            scanf("%s", buf);
            // 数据写入匿名管道
            write(pipefd[1], buf, strlen(buf));
            if (strcmp(buf, "exit") == 0)
            {
                break;
            }
            // 等待子进程读取数据, 不然终端的子进程输出的格式有问题
            usleep(100);
        }

        wait(NULL); // 等待子进程结束
        exit(0);
    }

    // 子进程
    else if (pid == 0)
    {
        close(pipefd[1]); // 关闭写端

        char buf[1024] = {0};
        while (1)
        {
            bzero(buf, sizeof(buf)); // 清空数据,避免数据残留
            // 读取匿名管道中的数据
            read(pipefd[0], buf, sizeof(buf)); //  `read()` 默认是阻塞的, 管道里没数据时，会卡在这里等！

            printf("子进程读取数据: %s\n", buf);

            // 如果父进程发送 "exit" 则子进程结束
            if (strcmp(buf, "exit") == 0)
            {
                break;
            }
        }
        exit(0);
    }

    return 0;
}