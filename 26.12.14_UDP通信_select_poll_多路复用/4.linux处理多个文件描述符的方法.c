#if 0
文件描述词操作

头文件
#include <unistd.h>
#include <fcntl.h>
函数原型
      int fcntl(int fd, int cmd, ... /* arg */ );

说明：fcntl() 用来操作文件描述词的一些特性。

参数 fd 代表欲设置的文件描述词，
参数 cmd 代表欲操作的指令。有以下几种情况：
      F_DUPFD 用来查找大于或等于参数 arg 的最小且仍未使用的文件描述词，并且复制参数 fd 的文件描述词。执行成功则返回新复制的文件描述词。请参考 dup2（）。
      F_GETFD 取得 close-on-exec 旗标。若此旗标的 FD_CLOEXEC 位为 0，代表在调用 exec() 相关函数时文件将不会关闭。
      F_SETFD 设置 close-on-exec 旗标。该旗标以参数 arg 的 FD_CLOEXEC 位决定。
      F_GETFL 取得文件描述词状态旗标，此旗标为 open() 的参数 flags。
      F_SETFL 设置文件描述词状态旗标，参数 arg 为新旗标，但只允许 O_APPEND、O_NONBLOCK 和 O_ASYNC 位的改变，其他位的改变将不受影响。
      F_GETLK 取得文件锁定的状态。
      F_SETLK 设置文件锁定的状态。此时 flcok 结构的 l_type 值必须是 F_RDLCK、F_WRLCK 或 F_UNLCK。如果无法建立锁定，则返回 -1，错误代码为 EACCES 或 EAGAIN。
      F_SETLKW 和 F_SETLK 作用相同，但是无法建立锁定时，此调用会一直等到锁定动作成功为止。若在等待锁定的过程中被信号中断时，会立即返回 -1，错误代码为 EINTR。
最后一个参数可以是 flock 结构指针，其定义如下：
      struct flcok
      {
      short int l_type;   /* 锁定的状态 */
      short int l_whence; /* 决定l_start位置 */
      off_t l_start;      /* 锁定区域的开头位置 */
      off_t l_len;        /* 锁定区域的大小 */
      pid_t l_pid;        /* 锁定动作的进程 */
      };
其中，l_type 有三种状态：
      F_RDLCK 建立一个供读取用的锁定
      F_WRLCK 建立一个供写入用的锁定
      F_UNLCK 删除之前建立的锁定

l_whence 也有三种方式：
      SEEK_SET 以文件开头为锁定的起始位置
      SEEK_CUR 以目前文件读写位置为锁定的起始位置
      SEEK_END 以文件结尾为锁定的起始位置

返回值：成功则返回 0，若有错误则返回 -1，错误原因存于 errno。
#endif

#include <stdio.h>

int main()
{
      // 第一种方法, 非阻塞轮循: 1.非阻塞轮询 ->  把文件描述符设置为非阻塞状态，这样系统就可以同时读取多个描述符的数据
      // long state = fcntl(sockdfd, F_GETFL);
      // state |= O_NONBLOCK; // 💡设置非阻塞状态  ，read 函数就不会阻塞，会立即返回
      // fcntl(sockfd, F_SETFL, state);

      // 第二种方法, 多任务并发  -> 每个一个文件描述符都创建一个线程去读取
      // #include <pthread.h>
      // int pthread_create(pthread_t * thread, const pthread_attr_t *attr, void *(*start_routine)(void *), void *arg);

      // 第三种方法, 异步信号  ->  注册一个信号处理函数，当前有数据读取时，触发信号函数进行读取 
      // // 1. 捕捉信号 SIGIO
      // signal(SIGIO, f);    // 注册信号处理函数 进行读取  
      // // 2. 设置信号的属主：指定信号的接受者的 PID
      // fcntl(sockfd, F_SETOWN, PID);
      // // 3. 将套接字设置为异步工作模式：
      // long state  = fcntl(sockfd, F_GETFL);
      // state |= O_ASYNC;
      // fcntl(sockfd, F_SETFL, state);

      // 4. 多路复用: 
      // select多路复用: 让多个文件描述符在一个监听集合中，然后Linux系统去轮询这个集合中有数据可读的描述符！ 用于设计高并发服务器！
      // poll多路复用: `poll` 多路复用的功能与 `select` 是一样的，但是`poll`操作的是数组， `select` 操作的是文件描述符集合！ 
      // epoll 高并发多路复用: `epoll` 多路复用比 `select` 与  `poll` 性能都要高一些，所以在实现大量并发任务时可以采用 `epoll`  


      // select/poll/epoll 区别:
            // 1.select：目前在网络编程中基本被淘汰。唯一还有用武之地的是它的超时精度（可以精确到微秒，而 poll/epoll 是毫秒），或者需要跨平台到非常老的系统上时。
            // 2.poll：如果应用并发量不大（几百个连接），且需要跨平台（不仅是 Linux），可以考虑用 poll。
            // 3.epoll：如果是 Linux 平台下的高并发网络服务（如 Web 服务器、聊天室、消息队列），必须用 epoll。只有当连接数少且连接非常活跃时，epoll 的回调机制优势不明显，甚至可能因为维护红黑树导致性能略低于 poll/select，但这种极端场景在现代网络应用中极少见。
}