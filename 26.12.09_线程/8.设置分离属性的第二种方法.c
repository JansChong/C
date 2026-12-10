#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#include <pthread.h>

void *my_thread(void *arg)
{
    // 强制将自身设置为分离状态,  这个线程是分离的, 无需 join 即可释放线程资源
    pthread_detach(pthread_self());
    return NULL;
}

int main()
{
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