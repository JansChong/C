// 标志位
// 扩展: 信号量的pv操作

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#if 0
一、问题的引入
线程1和线程2同时访问某一片内存空间，导致数据发生践踏。
如何去避免呢？？ 也就是线程1在访问这片内存空间时，别的线程不能进来。---使用同步互斥机制

二、同步互斥概念
1、同步概念
所谓同步，即同时起步，协调一致。不同的对象，对“同步”的理解方式略有不同。如，设备同步，是指在两个设备之间规定一个共同的时间参考；数据库同步，是指让两个或多个数据库内容保持一致，或者按需要部分保持一致；文件同步，是指让两个或多个文件夹里的文件保持一致等等。
但是在编程中、通信中所说的同步与生活中大家印象中的同步概念略有差异。“同”字应是指协同、协助、互相配合。主旨在协同步调，按预定的先后次序运行。
2、线程同步互斥
线程同步，指一个线程发出某一功能调用时，在没有得到结果之前，该调用不返回。同时其它线程为保证数据一致性，不能调用该功能。？说白了就是使得线程处理任务时有先后的顺序，为了防止线程资源被抢占的问题。
"同步"的目的，是为了避免数据混乱，解决与时间有关的错误。实际上，不仅线程间需要同步，进程间、信号间等等都需要同步机制。
3、处理同步互斥方式有哪些
System-V 信号量      -> 进程
POSIX 有名信号量  -> 进程   posix 可移植操作系统接口
POSIX 无名信号量  -> 线程/进程
互斥锁      -> 线程
读写锁      -> 线程
#endif

int g_val = 0;
// 使用标志位 解决两个线程之间 数据践踏 的问题
int flag = 1;

// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine1(void *arg)
{
    // p操作, 标志位-1
    while (1)
    {
        // 只有标志位 为1, 才可以跳出循环
        if (flag == 1)
        {
            flag--; // 跳出循环之前,标志位设置为0
            break;
        }
    }

    g_val = 100;
    sleep(2); // 延时2秒，此时 线程2 执行 g_val = 200;  该变量的值已经被线程2改变了

    printf("start_routine1 g_val:%d\n", g_val);
    // v操作, 标志位+1
    flag++;
    pthread_exit(NULL);
}
// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine2(void *arg)
{
    // p操作, 标志位-1
    while (1)
    {
        // 只有标志位 为1, 才可以跳出循环
        if (flag == 1)
        {
            flag--; // 跳出循环之前,标志位设置为0
            break;
        }
    }

    sleep(1); // 延时1秒，此时 线程1 执行 g_val = 100;
    g_val = 200;

    printf("start_routine2 g_val:%d\n", g_val);

    // v操作, 标志位+1
    flag++;
    pthread_exit(NULL);
}
int main()
{
    // 创建一条子线程
    pthread_t thread1;
    pthread_create(&thread1, NULL, start_routine1, NULL);
    // 创建一条子线程
    pthread_t thread2;
    pthread_create(&thread2, NULL, start_routine2, NULL);

    // 等待子线程退出
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    return 0;
}