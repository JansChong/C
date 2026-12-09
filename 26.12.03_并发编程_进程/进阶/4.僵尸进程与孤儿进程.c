#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(int argc, char const *argv[])
{

#if 0
    // 僵尸进程： 子进程死亡， 父进程未回收子进程的内存资源，该子进程就是一个僵尸进程

    // 用for循环创建 子进程
    for(int i = 0; i < 10; i++)
    {
        pid_t pid = fork();

        if(pid == 0) // 子进程
        {
            printf("child pid = %d 死亡\n", getpid());
            
            return 0; // 子进程死亡，父进程继续运行
        }
    }

    printf("父进程 %d 继续运行\n", getpid());
    getchar(); // 阻塞等待，程序不会结束，  父进程不会回收子进程的资源， 子进程成为僵尸进程

    // ps -e  看到有一些 <defunct> 的进程，就是僵尸进程， 僵尸进程会一直占用系统资源
#endif


    // 孤儿进程： 父进程死亡， 子进程还在运行，该子进程成为孤儿进程， 系统会自动将孤儿进程的父进程设置为1号进程（init进程），由 init 进程负责回收，避免资源泄漏 。 （即孤儿进程由system系统进程管理）

    // 用for循环创建 子进程
    for(int i = 0; i < 10; i++)
    {
        pid_t pid = fork();

        if(pid == 0) // 子进程
        {
            printf("child pid = %d 阻塞等待\n", getpid());
            while(1); // 阻塞等待，子进程不会结束，  
        }
    }

    sleep(1); // 父进程睡眠1秒，保证子进程创建后，父进程再死亡

    printf("父进程 %d 死亡\n", getpid());
    return 0; // 父进程死亡，子进程还在阻塞等待，子进程变成孤儿进程

    // 通过ps -e 或 ps -ef 查看孤儿进程, 孤儿进程由system系统进程管理，system系统进程会回收孤儿进程的资源，孤儿进程不会成为僵尸进程
    // 通过 pstree 查看孤儿进程由谁管理
    // killall -9 进程名称 杀死孤儿进程
    // 通过 pstree 查看， 发现系统进程后面没有孤儿进程了

}