#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#if 0
创建一条POSIX线程非常简单，只需指定线程的执行函数即可，但函数接口看起来比较复杂，细节如下：

#include <pthread.h>

int pthread_create(pthread_t *thread,
                   const pthread_attr_t *attr,
                   void *(*start_routine) (void *),
                   void *arg);
参数说明：
    thread：新线程的TID
    attr：线程属性，若创建标准线程则该参数可设置为NULL
    start_routine：线程函数
    arg：线程函数的参数

返回值：
成功后，pthread_create（）返回0；当发生错误时，它会返回一个错误号。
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

    while (1)
    {
        printf("主线程 123\n");
        sleep(1);
    }
    
    // 主线程执行 while 输出 123
    // 子线程执行 my_thread_msg 函数, 函数执行while输出abc
}