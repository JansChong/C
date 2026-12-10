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

      // 在这里取消子线程1
      // pthread_cancel(thread1); // 带锁取消, 造成死锁
      // 用取消例程函数 来解决死锁问题, 防止线程带锁取消

      // 造成死锁的情况: 
      // 带锁取消, 造成死锁
      // 对同一个锁上锁两次 (线程试图对同一个互斥量 A 加锁两次。)
      // 线程 1 拥有 A 锁，请求获得 B 锁；线程 2 拥有 B 锁，请求获得 A 锁

      // 死锁的四个必要条件
      // 1.互斥条件 ---------- 一个资源只允许一个任务访问
      // 2.请求与保持条件 ---- 一个任务请求资源而阻塞时,对已有资源保持不放
      // 3.不可剥夺条件 ------ 任务已经获取的资源，在未使用完之前，不可强行剥夺
      // 4.循环等待条件 ------ 任务之间形成一种头尾相接的循环等待资源关系

      // 如何解决死锁问题
      // 1）预防死锁
      // 资源一次性分配(破坏请求和保持条件)
      // 资源可剥夺,当任务资源未满足时,释放已占用资源(破坏不可剥夺条件)
      // 资源有序分配,给每个资源编号,按照编号的顺序请求和释放资源(破坏循环等待条件)
      // 2）避免死锁
      // 由于预防死锁的方法会严重损坏系统性能,可以使用较弱的限制来避免死锁
      // 在避免死锁的策略中，实现预先分析此次资源分配是否可能导致不安全状态,如果此次分配可能导致不安全,则任务等待
      // 常见的避免死锁的算法有银行家算法....
      // 3）检测死锁
      // 可以为任务和资源指定编号,在此基础上为任务和资源建立一个有向图
      // 检测有向图中是否有环,有环则发生死锁
      // 4）解决死锁
      // 发现任务进入死锁,将任务从死锁状态解脱出来
      // 剥夺资源
      // 撤销任务
      
      
      // 等待子线程退出
      pthread_join(thread1, NULL);
      pthread_join(thread2, NULL);

      // 销毁互斥锁
      pthread_mutex_destroy(&m);
      return 0;
}