#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

// int i = 0;

void *my_thread_msg(void *arg)
{
    // i++;
    // printf("子线程 %d\n", i);  // 因为线程之间的并发, i被多个进程争抢，形成"竞态", 而且线程退出后，资源会被复用

    // 让子线程存活一小段时间，防止瞬间退出导致资源被复用
    // 这样能更真实地测试系统同时存在的线程上限
    // sleep(3000); //  9606 ~ 9607

    // while (1){};  // 不会退出线程，一直卡住
    // 不写内容 或者 写入 pthread_exit(NULL);  // 32753
    // sleep(3000); //  9500 ~ 9699
}

int ret, count = 0;

int main(int argc, char const *argv[])
{

    while (1)
    {
        // 声明 新线程的TID
        pthread_t tid;
        // 创建线程:  pthread_create(线程tid, 线程属性, 线程函数, 线程函数参数)
        ret = pthread_create(&tid, NULL, my_thread_msg, NULL);

        // 成功后，pthread_create（）返回0；当发生错误时，它会返回一个错误号。
        // 如果创建失败
        if (ret != 0)
        {
            break;
        }

        count++;
    }

    printf("一共创建了 %d 个线程\n", count);
    return 0;

}