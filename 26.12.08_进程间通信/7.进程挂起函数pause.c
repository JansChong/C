#include <stdio.h>
#include <unistd.h>
#include <signal.h>

#if 0
进程挂起函数pause
头文件：#include <unistd.h>
函数原型：pid_t pause(void);
函数功能：使调用进程挂起直到捕捉到一个信号为止
返回值：如果捕捉到一个信号，则返回-1，errno被设置为捕捉到的信号值
#endif

void my_handler(int signum)
{
    printf("收到信号 %d \n", signum);
    printf("信号处理结束, pause即将恢复进程 \n");
}

int main(int argc, char const *argv[])
{
    // 捕获 ctrl+C 信号, 执行自定义处理函数
    signal(SIGINT, my_handler); 

    printf("hello \n");

    pause(); // 挂起进程，等待信号， 需要signal捕获一个信号且在函数内处理完，pause才能恢复进程， 且signal不能忽略信号, 否则pause不会恢复进程

    printf("world\n");

    return 0;
}
