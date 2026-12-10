#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <pthread.h>

#if 0
pthread_detach
将线程设置为分离状态，线程结束后自动回收资源。

头文件
#include <pthread.h>

函数原型
int pthread_detach(pthread_t thread);

说明：将指定线程设置为分离状态，分离的线程结束后会自动回收资源
返回值：成功返回 0，失败返回错误码
附加说明：分离的线程不能使用 pthread_join 等待
相关函数：pthread_create, pthread_join, pthread_self
#endif



void *my_thread(void *arg)
{
    // 强制将自身设置为分离状态,  这个线程是分离的, 无需 join 即可释放线程资源
    // pthread_self() 返回调用线程的线程id
    pthread_detach(pthread_self()); 

    printf("子线程正在运行\n");
    sleep(3);
    printf("子线程结束运行\n");
    pthread_exit(NULL); // 子线程退出, 分离状态的线程会自动释放资源

    return NULL;
}

int main()
{
    // 1. 创建线程
    pthread_t tid;
    pthread_create(&tid, NULL, my_thread, NULL);

    // 让子线程运行
    sleep(6); 


    // 此时,这个属性是分离的, 无法被接合
    int ret = pthread_join(tid, NULL);
    if (ret == 0)
    {
        printf("成功接合子线程, 释放子线程的资源\n");
    }
    else
    {
        printf("接合失败\n"); // √
    }
}