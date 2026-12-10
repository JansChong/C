#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <fcntl.h>    /* For O_* constants */
#include <sys/stat.h> /* For mode constants */
#include <semaphore.h>

#if 0
3. POSIX具名信号量
POSIX 具名信号量主要用在多进程间同步互斥，其 P/V 操作与匿名版本无异，其最大的特点是存在于文件系统 /dev/shm 中，可以被系统中任意有权限的进程打开。

3.1 创建和打开
POSIX 具名信号量使用如下接口创建：

#include <fcntl.h>    /* For O_* constants */
#include <sys/stat.h> /* For mode constants */
#include <semaphore.h>

// 打开具名信号量
sem_t *sem_open(const char *name, int oflag); 
// 创建具名信号量
sem_t *sem_open(const char *name, int oflag, mode_t mode, unsigned int value); 

返回值: 返回有名信号量的地址

说明
与文件IO函数 open() 类似，sem_open() 也提供了两个版本，初建时需要指定文件权限 mode 和初始值 value，后续再打开使用时则无需指定。

pv操作
#include <semaphore.h>
int sem_wait(sem_t *sem); // P操作 -1
int sem_post(sem_t *sem); // V操作 +1


// 关闭具名信号量
sem_close(s);

// 删除具名信号量
sem_unlink("mysem");

#endif

int g_val = 0;
sem_t *sem;

// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine1(void *arg)
{
      sem_wait(sem); // P操作

      g_val = 100;
      sleep(2); // 延时2秒，此时 线程2 执行 g_val = 200;  该变量的值已经被线程2改变了

      printf("start_routine1 g_val:%d\n", g_val);

      sem_post(sem); // V操作
      pthread_exit(NULL);
}

// 线程例程，创建一条线程之后，去执行这个函数
void *start_routine2(void *arg)
{
      sem_wait(sem); // P操作
      sleep(1);      // 延时1秒，此时 线程1 执行 g_val = 100;
      g_val = 200;

      printf("start_routine2 g_val:%d\n", g_val);

      sem_post(sem); // V操作
      pthread_exit(NULL);
}

int main()
{
      // POSIX 具名信号量主要用在多进程间同步互斥，其 P/V 操作与匿名版本无异，其最大的特点是存在于文件系统 /dev/shm 中，可以被系统中任意有权限的进程打开。
      // macOS 的命名信号量是 内核里的对象 ，只存在一张"名字表"里， 不落地成文件 ，所以在硬盘上任何目录都找不到它。想`ls` 、想`find` 都没用。
      // macOS 压根没有`/dev/shm` 这个目录 ，所以这条路在 Mac 上不存在。
      // ## macOS 上用 sem_open 的几条规矩
      //       1. 名字 必须以`/` 开头 ，比如`/my_sem` ；
      //       2. 名字里 只能有这一个斜杠 ，`/a/b` 是非法的；
      //       3. 名字别太长（Darwin 有限制，控制在几十个字符内稳妥）；
      //       4. 回调函数/多进程都会共享同一个名字 ，所以起名时最好带上用户名或 PID 避免撞车；
      //       5. 用完`sem_unlink` ，否则下次`O_CREAT | O_EXCL` 会报`EEXIST` 。

      // 设置具名信号量
      // sem_t *sem_open(const char *name, int oflag, mode_t mode, unsigned int value);
      sem = sem_open("mysem", O_CREAT, 0666, 1);
      if(){}

      // 创建一条子线程
      pthread_t thread1;
      pthread_create(&thread1, NULL, start_routine1, NULL);
      // 创建一条子线程
      pthread_t thread2;
      pthread_create(&thread2, NULL, start_routine2, NULL);

      // 等待子线程退出
      pthread_join(thread1, NULL);
      pthread_join(thread2, NULL);

      // 关闭有名信号量
      sem_close(sem);
      // 删除有名信号量
      sem_unlink("mysem");

      return 0;
}