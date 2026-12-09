#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

#if 0
与进程类似，线程退出之后不会立即释放其所占有的系统资源，而会成为一个僵尸线程。其他线程可使用 pthread_join() 来释放僵尸线程的资源，并可获得其退出时返回的退出值，该接口函数被称为线程的接合函数：

int pthread_join(pthread_t tid, void **val);  // 二级指针就是对指针取地址

这里要获取主线程的线程号
pthread_self
#endif

// 全局变量, 主线程id
pthread_t _tid;

void *my_thread(void *arg)
{
    printf("子线程正在运行\n");

    void *res;
    // 如果指定线程没有结束，pthread_join 会阻塞，等待指定线程结束
    pthread_join(_tid, &res);
    printf("接收到主进程退出传递过来的消息: %s\n", (char *)res);

    // pthread_exit("hello world 666"); // pthread_exit函数 括号内的参数可以被 join 获取到
    // return "hello world 666"; // 线程函数return的值，也可以被 join 函数获取到

    exit(0);
}

int main(int argc, char const *argv[])
{
    // 获取主线程id
    _tid = pthread_self();

    // 1. 创建线程
    pthread_t tid;

    // 创建子线程(线程id, 线程属性, 线程函数, 线程函数的参数)
    pthread_create(&tid, NULL, my_thread, NULL);

    sleep(5); // 过5秒退出主线程
    pthread_exit("主线程已经退出,over over");
}