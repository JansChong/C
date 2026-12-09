#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

#if 0
与进程类似，线程退出之后不会立即释放其所占有的系统资源，而会成为一个僵尸线程。其他线程可使用 pthread_join() 来释放僵尸线程的资源，并可获得其退出时返回的退出值，该接口函数被称为线程的接合函数：

#include <pthread.h>

int pthread_join(pthread_t tid, void **val);  // 二级指针就是对指针取地址

接口说明：join函数是接合线程，可以释放线程的资源，并且获取该线程函数返回的值

若指定tid的线程尚未退出，那么该函数将持续阻塞。
若只想阻塞等待指定线程tid退出，而不想要其退出值，那么val可置为NULL。
若指定tid的线程处于分离状态，或不存在，则该函数会出错返回。
需要注意的是，包括主线程在内，所有线程的地位是平等的，任何线程都可以先退出，任何线程也可以接合另外一条线程。

return 成功返回0，失败返回错误码。
#endif

void *my_thread(void *arg)
{
    printf("子线程正在运行\n");
    sleep(2);
    // 线程退出
    printf("子进程即将退出\n");

    // pthread_exit("hello world 666"); // pthread_exit函数 括号内的参数可以被 join 获取到
    return "hello world 666"; // 线程函数return的值，也可以被 join 函数获取到
}

int main(int argc, char const *argv[])
{

    // 1. 创建线程
    pthread_t tid;

    // 创建子线程(线程id, 线程属性, 线程函数, 线程函数的参数)
    pthread_create(&tid, NULL, my_thread, NULL);

    void *res;
    // 如果子线程没有结束，pthread_join 会阻塞，等待子线程结束
    pthread_join(tid, &res);

    printf("接收到子进程退出传递过来的消息: %s\n", (char *)res);
}