#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>    /* For O_* constants */
#include <sys/stat.h> /* For mode constants */
#include <semaphore.h>

int g_val = 0;
// 互斥锁是一个特殊的变量，定义如下：
pthread_mutex_t m;

// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine1(void *arg)
{

      // 上锁
      pthread_mutex_lock(&m);
      g_val = 100;
      sleep(2); // 延时2秒，此时 线程2 执行 g_val = 200;  该变量的值已经被线程2改变了

      printf("start_routine1 g_val:%d\n", g_val);

      // 解锁
      pthread_mutex_unlock(&m);
      pthread_exit(NULL);
}

// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine2(void *arg)
{
      // 上锁
      pthread_mutex_lock(&m);
      sleep(1); // 延时1秒，此时 线程1 执行 g_val = 100;
      g_val = 200;

      printf("start_routine2 g_val:%d\n", g_val);

      // 解锁
      pthread_mutex_unlock(&m);
      pthread_exit(NULL);
}

int main()
{
      // 初始化互斥锁
      pthread_mutex_init(&m, NULL);

      // 创建一条子线程
      pthread_t thread1;
      pthread_create(&thread1, NULL, start_routine1, NULL);
      // 创建一条子线程
      pthread_t thread2;
      pthread_create(&thread2, NULL, start_routine2, NULL);

      // 死锁
      // 在这里取消子线程1
      // pthread_cancel(thread1); // 取消例程函数 来解决死锁问题, 防止线程带锁取消

      // 等待子线程退出
      pthread_join(thread1, NULL);
      pthread_join(thread2, NULL);

      // 销毁互斥锁
      pthread_mutex_destroy(&m);
      return 0;
}