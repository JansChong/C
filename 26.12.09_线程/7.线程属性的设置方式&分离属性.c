#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#include <pthread.h>

void *my_thread(void *arg)
{
    // sleep(1);
    return NULL;
}

int main()
{

    // 设置线程属性有4个步骤:

    // 1. 定义 且 初始化属性变量 attr
    pthread_attr_t attr;
    pthread_attr_init(&attr);

    // 2. 设置线程属性 -- 有get和set两类函数, 属性有很多(看youdao笔记)
    // pthread_attr_set*
    // pthread_attr_get*

    // 比如: 这里用set函数, 设置 线程的 分离或接合 属性
    // 函数原型: pthread_attr_setdetachstate("属性变量", "分离属性 或 接合属性");
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED); // 分离属性, 这个线程是分离的, 无需 join 即可释放线程资源
    // pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE); // 接合属性, 这个线程是接合的, 需要调用 join 才能释放线程资源

    // 3. 创建线程
    pthread_t tid;
    pthread_create(&tid, &attr, my_thread, NULL);

    // 4. 销毁线程属性变量
    pthread_attr_destroy(&attr);

    // 此时,这个属性是分离的, 无法被接合
    int ret = pthread_join(tid, NULL);
    if (ret == 0)
    {
        printf("成功接合子线程, 释放子线程的资源\n");
    }
    else
    {
        printf("接合失败\n");
    }
}