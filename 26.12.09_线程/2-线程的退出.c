#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

#if 0
与进程类似，当一条线程执行完毕其任务时，可以使用如下接口来退出：

#include <pthread.h>

void pthread_exit(void *retval);

其中，参数retval是线程的返回值，对应线程执行函数的返回值。若线程没有数据可返回则可写成NULL。
这个线程的返回值可以通过pthread_join()来获取。

注意此函数与exit的区别：
pthread_exit(): 退出当前线程
exit(): 退出当前进程（即退出进程中的所有线程）

#endif

void *my_thread_msg(void *arg)
{
    while (1)
    {
        printf("子线程 %s\n", (char *)arg);
        sleep(1);
    }
}

int main(int argc, char const *argv[])
{
    // 声明 新线程的TID
    pthread_t tid;
    // 创建线程:  pthread_create(线程tid, 线程属性, 线程函数, 线程函数参数)
    pthread_create(&tid, NULL, my_thread_msg, "abc");

    // 主线程执行
    // while (1)
    // {
    //     printf("主线程 123\n");
    //     sleep(1);
    // }

    // 主线程执行 while 输出 123
    // 子线程执行 my_thread_msg 函数, 函数执行while输出abc

    // 一个进程中各个线程是平行并发运行的，运行主函数main()的线程被称为主线程，主线程是可以比其他线程先退出的，比如：
    // 主线程先退出
    // printf("主线程即将退出\n"); // 打印
    // pthread_exit(NULL); // 主线程退出
    // printf("主线程已经退出\n"); // 不打印，子线程还在运行
    // 主线程退出后，其余线程可以继续运行，但请注意，上述代码中如果主线程不调用 pthread_exit() 的话，那么相当于退出了整个进程，则子线程也会被迫退出。
    

    printf("即将退出进程\n");
    sleep(5);
    exit(0); // 退出整个进程，包括所有线程
    printf("进程已经退出");
}