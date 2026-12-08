#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>

// 头文件
//     #include <unistd.h>
// 函数原型
//      int pipe(int filedes[2]);
// 说明
//      pipe()会建立管道，并将文件描述符由参数filedes数组返回。
//      filedes[0]为管道里的读取端，filedes[1]则为管道的写入端
// 返回值
//      若成功则返回零，否则返回-1，错误原因存于errno中

int main(int argc, char const *argv[])
{

    // 创建管道文件
    int pipefd[2];
    // 执行pipe函数,得到两个文件描述符, 数组0是读端, 数组1是写端
    int ret = pipe(pipefd);
    if (ret == -1)
    {
        perror("pipe error");
        return -1;
    }

    // 创建一个子进程
    pid_t pid = fork();
    if (pid > 0)
    {
        char buf[1024] = {0};
        // 父进程
        close(pipefd[0]); // 关闭读端
        printf("父进程输入:");
        // 键盘输入
        scanf("%s", buf);
        // 写入管道
        write(pipefd[1], buf, strlen(buf));
        exit(0);
    }
    else if (pid == 0)
    {
        char buf[1024] = {0};
        // 子进程
        close(pipefd[1]); // 关闭写端
        // 从管道读取数据
        read(pipefd[0], buf, 1024);
        printf("子进程读取 buf = %s\n", buf);
        exit(0);
    }
    else
    {
        perror("fork error");
        return -1;
    }

    return 0;
}