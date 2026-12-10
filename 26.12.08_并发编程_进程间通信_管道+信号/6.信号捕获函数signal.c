#include <stdio.h>
#include <signal.h>
#include <unistd.h>

#if 0
头文件
#include <signal.h>

函数原型
    void (* signal( int signum, void(* handler)(int) ) ) (int);
说明：signal()会依参数signum 指定的信号编号来设置该信号的处理函数。
当指定的信号到达时就会跳转到参数handler指定的函数执行。如果参数handler不是函数指针，则必须是下列两个常数之一：
    SIG_IGN 忽略参数signum指定的信号。
    SIG_DFL 将参数signum 指定的信号重设为核心预设的信号处理方式。

返回值：返回先前的信号处理函数指针，如果有错误则返回SIG_ERR(-1)。

附加说明：在信号发生跳转到自定的handler处理函数执行后，系统会自动将此处理函数换回原来系统预设的处理方式，如果要改变此操作请改用sigaction()。
#endif

#if 0
头文件：
#include <signal.h>

函数原型：
    sighandler_t signal(int signum, sighandler_t handler);

函数功能：捕获一个指定信号

参数：
    signum：要捕获的信号
    handler：捕捉的动作行为
        SIG_IGN：忽略信号
        SIG_DFL：使用默认动作
        回调函数：自定义动作
#endif

void my_handler(int signum){
    printf("收到信号 %d \n",signum);


    if (signum == 2)
    {
        // 退出程序
        kill(getpid(), SIGKILL);
    }
}

int main(int argc, char const *argv[])
{

#if 0
    // 参数1: 捕获SIGINT信号,  ctrl+c发送的终止信号, 2号信号
    // 参数2: SIG_IGN, 忽略信号, 不做处理
    signal(SIGINT, SIG_IGN); // 忽略 SIGINT信号, 按ctrl+c 不会终止程序

#elif 0
    // 参数1: 捕获SIGINT信号,  ctrl+c发送的终止信号, 2号信号
    // 参数2: SIG_DFL, 使用默认动作
    signal(SIGINT, SIG_DFL); // 恢复默认行为, 按ctrl+c 退出程序

#elif 1
    // 参数1: 捕获SIGINT信号,  ctrl+c发送的终止信号, 2号信号
    // 参数2: 回调函数, 自定义处理方式
    signal(SIGINT, my_handler); // 自定义处理函数

#endif

    // 不断循环, 通过终端捕获信号并处理进程，查看输出情况
    while (1)
    {
        printf("hello world\n");
        sleep(1);
    }
}


// 9 和 19 号信号无法捕获、处理

// 拓展:  共享内存、 消息队列、 信号量集、套接字
