#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#if 0
设置线程响应取消的状态。  -> pthread_setcancelstate()  -> man 3 pthread_setcancelstate

#include <pthread.h>
int pthread_setcancelstate(int state, int *oldstate);

参数：
state：
    PTHREAD_CANCEL_ENABLE  -> 能响应   -> 线程默认属性 -> 是马上响应，还是延迟响应  -> 取决于type。
    PTHREAD_CANCEL_DISABLE  -> 不能响应
oldstate：保留之前的状态，如果不关心，则填NULL。

返回值：
    成功：0
    失败：非0错误码。
#endif

void *my_thread(void *arg)
{
    // 设置线程响应取消的状态: 默认, 响应取消函数
    pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);

    // 设置线程响应取消的类型: 
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL); // 立即响应, 马上取消, macOS不支持
    // pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL); // 延迟响应 需要遇到取消点(函数)才能被取消线程
    
    // 如何响应取决于 type, 取消类型有两种:
    // PTHREAD_CANCEL_ASYNCHRONOUS  立即响应
    // PTHREAD_CANCEL_DEFERRED  延迟响应， （延迟响应 需要遇到取消点(函数)才能被取消线程）
    // 默认是延迟响应，需要有取消点
    
    while (1)
    {
        printf("子线程运行中\n");
        // sleep(1); //取消点
    }

    pthread_exit("exit message!");
}

int main(int argc, char const *argv[])
{
    // 可以设置线程是否响应取消的状态
    // 也就是说，线程可以拒绝响应 cancel
    // 所以cancel不能保证 100% 取消线程

    // 创建子线程
    pthread_t tid;
    pthread_create(&tid, NULL, my_thread, NULL);

    // 让子线程执行, 把子线程设置成立即取消模式
    sleep(1);

    printf("准备取消子线程\n"); // √
    int ret = pthread_cancel(tid);
    if (ret == 0)
    {
        printf("子线程取消成功!\n"); // √ 不响应时 有输出 “子线程取消成功” 但实际上 子线程还在执行
    }
    else
    {
        printf("线程取消失败!\n");
    }

    void *retval;
    ret = pthread_join(tid, &retval); // 接合子线程, 拿到其退出值, 如果子线程没有取消或退出, join会阻塞
    if (ret == 0)
    {
        printf("回收子线程成功\n");

        printf("子线程的退出值是: %s\n", (char *)retval); // 响应取消时,  段错误: 获取不到子线程的退出值, 因为子线程响应取消, 是没有用 exit或return 携带退出值的
    }

    printf("主线程结束\n");
}