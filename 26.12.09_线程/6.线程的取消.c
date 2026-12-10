#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

#if 0

pthread_cancel 是 POSIX 线程库中用于‌向指定线程发送 "取消请求" 的函数，调用成功返回 0‌，但线程不会立即停止，需等待到达取消点才会真正退出 。‌

函数怎么调用

‌头文件与原型‌：需包含 <pthread.h> 头文件，
函数原型为 int pthread_cancel(pthread_t thread);
编译时通常需要链接 pthread 库（如使用 -pthread 参数）。

‌参数说明‌：thread 参数是目标线程的线程 ID，表示要向哪个线程发送取消请求 。

‌返回值含义‌：成功时返回 0，表示取消请求已成功排队；失败时返回非零错误码，如 ESRCH 表示指定的线程不存在 。‌‌‌

线程怎么才会真正停
‌取消请求不是立即生效‌：调用 pthread_cancel 只是发送信号，线程会继续运行，直到到达某个“取消点”才会检查并执行退出动作 。
‌取消点是什么‌：取消点是线程检查是否被取消的特定位置，通常是系统调用函数（如 read、write、sleep、open 等），执行这些函数时线程会进入内核并检查取消信号 。
‌主动设置取消点‌：如果线程中没有系统调用，可以调用 pthread_testcancel() 函数手动插入一个取消点，执行该函数时线程会检查取消状态 。


与进程类似，线程退出之后不会立即释放其所占有的系统资源，而会成为一个僵尸线程。其他线程可使用 pthread_join() 来释放僵尸线程的资源，并可获得其退出时返回的退出值，该接口函数被称为线程的接合函数：
int pthread_join(pthread_t tid, void **val);  // 二级指针就是对指针取地址

主线程执行完
但是用代码阻塞，不让进程结束
此时子进程还在执行，
可以使用 pthread_cancel 取消掉子线程
取消之后，可以使用join释放线程资源， 而join会阻塞，直到子线程确实结束(确实取消)
但是cancel无法传递值, 所以join拿不到取消的值， join只能拿到exit中传递出来的值
#endif

void *my_thread(void *arg)
{
    while (1)
    {
        sleep(1); // 取消点函数, cancel默认是延迟响应的, 需要遇到取消点函数才会cancel
        printf("子线程正在运行\n");
    }

    // 这里被循环阻塞了, 不会执行退出, 也没有值传递到外面
    pthread_exit("子线程传递值出去外面");
    
    // 不过子线程在外面被cancel取消了, 所以还是没有值传递到外面
}

int main(int argc, char const *argv[])
{
    // 1. 创建线程
    pthread_t tid;
    // 创建子线程(线程id, 线程属性, 线程函数, 线程函数的参数)
    pthread_create(&tid, NULL, my_thread, NULL);

    sleep(5); // 过5秒退出主线程

    printf("准备取消子线程\n");
    int ret = pthread_cancel(tid); 
    // ‌取消请求不是立即生效‌：调用 pthread_cancel 只是发送信号，线程会继续运行，直到到达某个“取消点”才会检查并执行退出动作 。
    // 既然这里没有取消子线程, 那么就会继续执行子线程的函数, 在子线程中有一个sleep, 刚好是取消点函数, 于是子线程取消成功了
    if (ret == 0)
    {
        printf("取消成功\n");
    }

    void *res;
    ret = pthread_join(tid, &res);
    if(ret == 0){
        printf("join回收线程资源成功\n");
    }
    printf("接收到子资源传递到外面的值 %s\n", (char *)res); // 段错误:  因为子线程被cancel取消了，所以子线程无退出值

    printf("主线程结束\n");
    getchar(); // 阻塞等待
}