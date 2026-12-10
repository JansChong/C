#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>    /* For O_* constants */
#include <sys/stat.h> /* For mode constants */
#include <semaphore.h>

#if 0
对于互斥锁而言，凡是涉及临界资源的访问一律加锁，这在并发读操作的场景下会大量浪费时间。要想提高访问效率，就必须要将对资源的读写操作加以区分：读操作可以多任务并发执行，只有写操作才进行恰当的互斥。这就是读写锁的设计来源。
互斥锁的缺陷: 互斥锁无论是读取共享资源，还是修改共享资源，都要上锁，而是在上锁期间，不能被别的线程上锁。



假设有4个线程, 12要写数据, 34要读数据, 如果都加互斥锁, 上一个线程没有解锁, 其他线程都被阻塞,无法上锁
为了提高效率, 可以让3和4同时读取, 只有在写操作时才需要互斥
总之: 写独占,读共享


读写锁状态
特别强调：读写锁只有一把，但其具备两种状态：
1）读模式下加锁状态 (读锁)
2）写模式下加锁状态 (写锁)

4、读写锁特性
1）读写锁是“写模式加锁”时， 解锁前，所有对该锁加锁的线程都会被阻塞。(有一个线程在写操作，其他加速哟的)
2）读写锁是“读模式加锁”时， 如果线程以读模式对其加锁会成功；如果线程以写模式加锁会阻塞。
3）读写锁也叫共享-独占锁。当读写锁以读模式锁住时，它是以共享模式锁住的；当它以写模式锁住时，它是以独占模式锁住的。写独占、读共享。
4）读写锁非常适合于对数据结构读的次数远大于写的情况。
5）写锁优先级高.

#endif

int money = 2000;
pthread_mutex_t mutex; // 互斥锁
pthread_cond_t cond;   // 条件变量

// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine1(void *arg)
{
      pthread_mutex_lock(&mutex);
      printf("test 1\n");

      // 如果钱不够
      while (money < 1000)
      {
            printf("测试1\n");
            pthread_cond_wait(&cond, &mutex);
      }

      money -= 1000;
      printf("routine1 拿到钱了，当前银行卡余额:%d\n", money);

      pthread_mutex_unlock(&mutex);
      return NULL;
}


// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine2(void *arg)
{
      pthread_mutex_lock(&mutex);
      printf("test 2\n");

      // 如果钱不够
      while (money < 1000)
      {
            printf("测试2\n");
            pthread_cond_wait(&cond, &mutex);
      }

      money -= 1000;
      printf("routine2 拿到钱了，当前银行卡余额:%d\n", money);

      pthread_mutex_unlock(&mutex);
      return NULL;
}


// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine3(void *arg)
{
      pthread_mutex_lock(&mutex);
      printf("test 3\n");

      // 如果钱不够
      while (money < 1000)
      {
            printf("测试3\n");
            pthread_cond_wait(&cond, &mutex);
      }

      money -= 1000;
      printf("routine3 拿到钱了，当前银行卡余额:%d\n", money);

      // sleep(5); // 唤醒条件变量, 条件变量会上锁, 其他条件变量虽然被唤醒但不能上锁无法往下执行, 直到上锁的条件变量解锁,其他条件变量才可以继续上锁、执行、解锁
      pthread_mutex_unlock(&mutex);
      return NULL;
}


// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine4(void *arg)
{
      pthread_mutex_lock(&mutex);
      printf("test 4\n");

      // 如果钱不够
      while (money < 1000)
      {
            printf("测试4\n");
            pthread_cond_wait(&cond, &mutex);
      }

      money -= 1000;
      printf("routine4 拿到钱了，当前银行卡余额:%d\n", money);

      pthread_mutex_unlock(&mutex);
      return NULL;
}


int main()
{
      // 初始化互斥锁
      pthread_mutex_init(&mutex, NULL);

      // 初始化条件变量
      pthread_cond_init(&cond, NULL);

      // 创建一条子线程
      pthread_t thread1;
      pthread_create(&thread1, NULL, start_routine1, NULL); // 写
      // 创建一条子线程
      pthread_t thread2;
      pthread_create(&thread2, NULL, start_routine2, NULL); // 写
      // 创建一条子线程
      pthread_t thread3;
      pthread_create(&thread3, NULL, start_routine3, NULL); // 读
      // 创建一条子线程
      pthread_t thread4;
      pthread_create(&thread4, NULL, start_routine4, NULL); // 读

      int i;
      for (i = 0; i < 5; i++) // 等待5s,之后，父亲过来打钱了
      {
            printf("当前延时%d\n", i);
            sleep(1);
      }
      printf("父亲第一次准备打钱了.....\n");
      // 根据子线程的状态 在这里判断当前有没有线程在等待
      pthread_mutex_lock(&mutex);   // 上锁
      money += 1000;                // 打钱
      pthread_mutex_unlock(&mutex); // 解锁
      // 父亲拿着喇叭 全部唤醒 所有在条件变量中等待的孩子
      pthread_cond_broadcast(&cond);

      for (i = 0; i < 5; i++) // 等待5s,之后，父亲过来打钱了
      {
            printf("当前延时%d\n", i);
            sleep(1);
      }
      printf("父亲第二次准备打钱了.....\n");
      // 根据子线程的状态 在这里判断当前有没有线程在等待
      pthread_mutex_lock(&mutex);   // 上锁
      money += 1000;                // 打钱
      pthread_mutex_unlock(&mutex); // 解锁
      // 父亲拿着喇叭 全部唤醒 所有在条件变量中等待的孩子
      pthread_cond_broadcast(&cond);

      // 等待子线程退出
      pthread_join(thread1, NULL);
      pthread_join(thread2, NULL);
      pthread_join(thread3, NULL);
      pthread_join(thread4, NULL);

      // 销毁互斥锁
      pthread_mutex_destroy(&mutex);
      // 销毁条件变量
      pthread_cond_destroy(&cond);

      return 0;
}