#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/types.h>

// 服务器端口号
#define SERVER_PORT 50000
#define SERVER_IP "192.168.63.71"

struct timeval tv;  // 超时结构体

#if 0
头文件
/* 根据POSIX.1-2001标准 */
#include <sys/select.h>

/* 根据早期标准 */
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

函数原型
int select(
      int nfds,  // 要监听的 最大的文件描述符 加 1
      fd_set *readfds,        // 此描述符集 只关注读 
      fd_set *writefds,       // 此描述符集 只关注写 
      fd_set *exceptfds,      // 此描述符集 只关注异常 
      struct timeval *timeout // 超时时间
);

说明：select() 用来等待文件描述符状态的改变。

select 底下的宏提供了处理这三种描述符集的方式：
      FD_ISSET(int fd, fd_set *set); 用来测试描述符集中的fd(在读、写、异常情况中)是否活跃, 活跃为真,否则为假；
      FD_SET(int fd, fd_set*set); 将fd添加到描述符集中；
      FD_CLR(inr fd, fd_set* set); 将fd在描述符集中清除；
      FD_ZERO(fd_set *set); 用来清除描述符集。

参数：timeout 为结构体 timeval，用来设置 select() 的等待时间。其结构定义如下：

struct timeval {
    time_t tv_sec;     /* seconds */
    time_t tv_usec;    /* microseconds */
};
如果参数 timeout 设为 NULL 则表示 select() 没有 timeout。

返回值：执行成功则返回文件描述符状态已改变的个数，如果返回 0 代表在描述符状态改变前已超过 timeout 时间，当有错误发生时则返回 -1，错误原因存于 errno
#endif

int main(int argc, char const *argv[])
{

      // 1. 创建套接字, 成功返回网络通信对象, 失败返回-1
      int server_fd = socket(AF_INET, SOCK_STREAM, 0);
      if (server_fd == -1)
      {
            perror("创建套接字失败");
            return -1;
      }

      // 2. 绑定服务器的IP和端口

      // 定义 服务器的IP与端口 的结构体
      struct sockaddr_in s_addr;
      memset(&s_addr, 0, sizeof(s_addr));
      s_addr.sin_family = AF_INET;                   // ipv4
      s_addr.sin_port = htons(SERVER_PORT);          // 本地端口转网络端口
      s_addr.sin_addr.s_addr = inet_addr(SERVER_IP); // 设置IP地址 -- inet_addr() 参数cp所指的网络地址"字符串" 转换成网络所使用的二进制数字

      // 绑定IP和端口
      int ret = bind(server_fd, (struct sockaddr *)&s_addr, sizeof(s_addr));
      // 返回值：成功则返回 0，失败返回 -1, 错误原因存于 errno 中
      if (ret == -1)
      {
            perror("绑定失败");
            return -1;
      }

      // 3. 开启监听
      ret = listen(server_fd, 5);
      // 成功  0  失败  -1
      if (ret == -1)
      {
            perror("监听失败");
            return -1;
      }
      else
      {
            printf("监听中, 等待客户端连接\n");
      }

      // ********************************
      // 创建一个文件描述符集合 (此描述符集 只关注读)
      fd_set readfds;
      // 这里存储需要监视的最大文件描述符(int),  max_fd永远存:要监听的最大fd本身,有新的描述符需要监听时,max_fd要更新
      int max_fd = server_fd; // 这里放socket的文件描述符(server_fd), 记录socket是否有变动 (新连接)

      // 用了 select 还需要数组吗？ 需要！ select 有个很“健忘”的特性 —— 它不帮你记住任何客户端。  select的工作流程在循环内: ①每次都要清空集合。②只放了server_fd进去。③内核检查完后会修改这个集合，只剩活跃的fd
      // 这里用来记录 每一个连接的 客户端
      int fd_array[1024];
      memset(fd_array, -1, sizeof(fd_array)); // 把文件描述符清理成-1, 文件描述符0是键盘
      // ********************************

      // 准备结构体接收客户端的地址
      struct sockaddr_in c_addr;
      // 客户端地址的大小
      socklen_t len = sizeof(c_addr);

      // 4. 等待客户连接:
      while (1)
      {

            // select的工作流程
            // ①每次都要清空集合。
            FD_ZERO(&readfds);
            // ②只放了server_fd到集合中。
            FD_SET(server_fd, &readfds);

            // 每一次清空集合以后,  将数组(记录每一个连接客户端new_fd)中的文件描述符加入集合
            for (int i = 0; i < 1024; i++)
            {
                  // 只要有空位就插入
                  if (fd_array[i] != -1)
                  {
                        FD_SET(fd_array[i], &readfds); // 把 fd 描述符 添加到  集合中
                        if (fd_array[i] > max_fd)
                        {
                              max_fd = fd_array[i];
                        }
                  }
            }

            // 设置超时时间
            // struct timeval tv; 结构体定义不要放在循环里面
            tv.tv_sec = 2;  // 2秒
            tv.tv_usec = 0; // 微妙
            // 使用时需要取地址

            // 调用select函数 监听文件描述符集合 (此描述符集只关注读!)
            int ret = select(max_fd + 1, &readfds, NULL, NULL, NULL); // 最后一个参数是超时时间的结构体地址
            //  返回值: 成功大于0  超时等于 0   失败-1
            if (ret == -1)
            {
                  perror("监听失败");
                  return -1;
            }
            else if (ret == 0)
            {
                  // 虽然这里没有设置超时时间, 但是也留着吧
                  printf("timeout");
                  continue;
            }
            // else > 0, 即 有活跃的 文件描述符
            // ③内核(select)检查完后会修改这个集合，只剩活跃的fd (活跃的fd包括: 1.server_fd来新连接,  2.new_fd来新消息)
            // 一次select返回可能有好几个客户端同时发来了数据,  如果已经处理了, 那么活跃的fd会被取消; 如果一次只处理一个, 那么剩下的未处理的会在下次select继续报告活跃!
            // 也就是说, select报告的活跃可以在代码中一次性处理掉, 比如下面的 (2. 有客户端发送数据) 就是一次处理多条活跃消息

            // 1. 有客户端连接
            // int FD_ISSET(int fd, fd_set *set);  判断fd是否为活跃状态(只关注读)  如果活跃返回真
            if (FD_ISSET(server_fd, &readfds))
            {
                  // 新连接的 客户端fd
                  int new_fd = accept(server_fd, (struct sockaddr *)&c_addr, &len);
                  if (new_fd == -1)
                  {
                        perror("客户端连接失败");
                        continue;
                  }
                  // inet_ntoa(c_addr.sin_addr)  将参数所指的网络二进制的数字转换成网络地址，然后将指向此"网络地址字符串"的指针返回
                  // 小毛病 `c_addr` 是 accept 时 最后一个 连接的客户端地址，不是当前 recv 的这个客户端。如果有 A、B 两个客户端，B 发消息时打印的还是 A 的 IP，张冠李戴。
                  printf("有客户端连接: client ip:%s, client port:%d\n", inet_ntoa(c_addr.sin_addr), ntohs(c_addr.sin_port));

                  // 遍历整个数组
                  for (int i = 0; i < 1024; i++)
                  {
                        // 找到数组中的空位
                        if (fd_array[i] == -1)
                        {
                              // 将新接入的客户端(new_fd)存放到数组中 (记录每一个连接的客户端的)
                              fd_array[i] = new_fd;
                              break; // 放完立刻跳出for循环
                        }
                  }
            }

            // 2. 有客户端发送数据
            // 一次select返回可能有好几个客户端同时发来了数据, 这个循环可以一次性处理掉
            for (int i = 0; i < 1024; i++)
            {
                  char buf[1024] = {0};

                  // FD_ISSET() 判断 fd 是否为活跃状态 -- 有客户端发送数据
                  if (fd_array[i] != -1 && FD_ISSET(fd_array[i], &readfds))
                  {
                        bzero(buf, sizeof(buf)); // 清0
                        int ret = recv(fd_array[i], buf, sizeof(buf) - 1, 0);
                        if (ret > 0)
                        {
                              printf("接收到客户端%s的数据: %s\n", inet_ntoa(c_addr.sin_addr), buf);
                              // 如果加break;就一次只处理一条数据, 那么没读取的消息会在下次select继续报告活跃!
                        }
                        else if (ret == 0)
                        {
                              printf("客户端断开连接\n");
                              close(fd_array[i]); // 释放文件描述符
                              fd_array[i] = -1;   // 数组中的重新赋值为-1
                              continue;
                        }
                        else
                        {
                              perror("读取失败");
                              continue;
                        }
                  }
            }
      }

      // 6. 关闭套接字
      close(server_fd);
      return 0;
}