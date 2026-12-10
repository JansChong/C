#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>    /* For O_* constants */
#include <sys/stat.h> /* For mode constants */
#include <semaphore.h>

#if 0
2. POSIX匿名信号量
头文件: 
#include <semaphore.h>

2.1 定义
sem_t s;

2.2 初始化
int sem_init(sem_t *sem, int pshared, unsigned int value);

接口说明：
      sem：待初始化信号量指针
      pshared：指定信号量的作用范围
            0：作用于进程内的线程间
            非0：作用于进程间
      value：信号量的初始值

示例
      sem_t s;
      int main()
      {
            // 初始化POSIX匿名信号量：
            // 将其设定为在本进程内的个线程间使用
            // 并将其初始值设定为1
            sem_init(&s, 0, 1);
      }
#endif 


int g_val = 0;
sem_t sem;

// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine1(void *arg)
{
      sem_wait(&sem); // P操作

      g_val = 100;
      sleep(2); // 延时2秒，此时 线程2 执行 g_val = 200;  该变量的值已经被线程2改变了

      printf("start_routine1 g_val:%d\n", g_val);

      sem_post(&sem); // V操作
      pthread_exit(NULL);
}

// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine2(void *arg)
{
      sem_wait(&sem); // P操作
      sleep(1); // 延时1秒，此时 线程1 执行 g_val = 100;
      g_val = 200;

      printf("start_routine2 g_val:%d\n", g_val);

      sem_post(&sem); // V操作
      pthread_exit(NULL);
}

int main()
{
      // 设置无名信号量,  macOS只支持有名信号量, 没实现无名信号量, 标志为(已经废弃)
      int ret = sem_init(&sem, 0, 1); // 成功返回0, 失败返回-1
      if(ret == 0){
            printf("成功设置无名信号量\n");
      }else{
            perror("出错了");
      }

      // 创建一条子线程
      pthread_t thread1;
      pthread_create(&thread1, NULL, start_routine1, NULL);
      // 创建一条子线程
      pthread_t thread2;
      pthread_create(&thread2, NULL, start_routine2, NULL);

      // 等待子线程退出
      pthread_join(thread1, NULL);
      pthread_join(thread2, NULL);

      // 销毁无名信号量
      sem_destroy(&sem);

      return 0;
}