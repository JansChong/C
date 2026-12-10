#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define BUF_MAX 5  // 最大数量为5
int buf[BUF_MAX]; // 顺序队列 —— 数组

int front = 0, rear = 0, count = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;        // 互斥锁静态初始化
pthread_cond_t cond_not_full = PTHREAD_COND_INITIALIZER;  // 条件变量静态初始化, 不满
pthread_cond_t cond_not_empty = PTHREAD_COND_INITIALIZER; // 条件变量静态初始化, 不空

// 生产者
void *producer(void *arg)
{
      int id = *(int *)arg;
      for (int i = 0; i < 10; i++)
      {
            pthread_mutex_lock(&mutex);

            // 缓冲区满，等待空位
            while (count == BUF_MAX)
            {
                  pthread_cond_wait(&cond_not_full, &mutex);
            }

            buf[rear] = i; // 第一个数据
            rear = (rear + 1) % BUF_MAX; // 解决假溢出问题
            count++; // 有一个资源

            printf("生产者%d 生产：%d，库存：%d\n", id, i, count);

            pthread_cond_signal(&cond_not_empty); // 唤醒消费者

            pthread_mutex_unlock(&mutex);
            sleep(1);
      }
      return NULL;
}

// 消费者
void *consumer(void *arg)
{
      int id = *(int *)arg;
      for (int i = 0; i < 10; i++)
      {
            pthread_mutex_lock(&mutex);

            // 产品为空, 无法消费
            while (count == 0)
            {
                  // 条件变量, 解锁/上锁
                  pthread_cond_wait(&cond_not_empty, &mutex);
            }

            int data = buf[front];  
            front = (front + 1) % BUF_MAX;

            count--; // 产品 -1
            printf("消费者%d 消费：%d，库存：%d\n", id, data, count);

            pthread_cond_signal(&cond_not_full); // 唤醒生产者
            pthread_mutex_unlock(&mutex);
            sleep(2);
      }
      return NULL;
}

int main(void)
{
      // 创建两个线程
      pthread_t tid_p, tid_c;

      // 传递给线程例程函数的参数
      int pid = 1, cid = 1;
      
      pthread_create(&tid_p, NULL, producer, &pid);
      pthread_create(&tid_c, NULL, consumer, &cid);

      pthread_join(tid_p, NULL);
      pthread_join(tid_c, NULL);
      return 0;
}
