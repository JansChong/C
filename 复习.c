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
      fd_set *readfds, // 关注读 描述符集
      fd_set *writefds, // 关注写 描述符集
      fd_set *exceptfds, // 关注例外 描述符集
      struct timeval *timeout // 超时时间
);

说明：select() 用来等待文件描述符状态的改变。

select 底下的宏提供了处理这三种描述符集的方式：
      FD_CLR(inr fd, fd_set* set); 用来清除描述符集 set 中相关 fd 的位；
      FD_ISSET(int fd, fd_set *set); 用来测试描述符集 set 中相关 fd 的位是否为真；
      FD_SET(int fd, fd_set*set); 用来设置描述符集 set 中相关 fd 的位；
      FD_ZERO(fd_set *set); 用来清除描述符集 set 的全部位。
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
      // 创建一个文件描述符集合
      fd_set readfds;
      // 要监视的最大描述符+1
      int max_fd = server_fd; // 这里放socket的文件描述符, 记录socket是否有变动 (新连接)

      // 这里用来记录 每一个连接的 客户端
      int fd_array[1024];
      memset(fd_array, -1, sizeof(fd_array)); // 把文件描述符清理成-1, 文件描述符0是键盘
      int fd_index = 0;
      // ********************************

      // 4. 等待客户连接:
      struct sockaddr_in c_addr;      // 准备结构体 接收 客户端的地址
      socklen_t len = sizeof(c_addr); // 客户端地址的大小
      while (1)
      {
            // 每次连接, 都要清空集合
            FD_ZERO(&readfds);
            // server_fd 描述符 添加到  集合中
            FD_SET(server_fd, &readfds);

            // 将数组的文件描述符加入集合
            for (int i = 0; i < 1024; i++)
            {
                  if (fd_array[i] != -1)
                  {
                        FD_SET(fd_array[i], &readfds); // 把 fd 描述符 添加到  集合中
                        if (fd_array[i] > max_fd)
                        {
                              max_fd = fd_array[i];
                        }
                  }
            }

            // 调用select函数 监听文件描述符集合
            int ret = select(max_fd + 1, &readfds, NULL, NULL, NULL); // 最后一个参数是超时时间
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

            // 否则: 如果处理有活动的文件描述符 (socket有新连接)
            // 1. 有客户端连接
            // int  FD_ISSET(int fd, fd_set *set); //判断 fd 是否为活跃状态    是返回真  / 否返回假
            if (FD_ISSET(server_fd, &readfds))
            {
                  // 新连接的 客户端fd
                  int new_fd = accept(server_fd, (struct sockaddr *)&c_addr, &len);

                  if (new_fd == -1)
                  {
                        // 其他的才是真错误
                        perror("客户端连接失败");
                        continue;
                  }
                  // inet_ntoa(c_addr.sin_addr)  将参数所指的网络二进制的数字转换成网络地址，然后将指向此"网络地址字符串"的指针返回
                  // 小毛病 `c_addr` 是 accept 时 最后一个 连接的客户端地址，不是当前 recv 的这个客户端。如果有 A、B 两个客户端，B 发消息时打印的还是 A 的 IP，张冠李戴。
                  printf("有客户端连接: client ip:%s, client port:%d\n", inet_ntoa(c_addr.sin_addr), ntohs(c_addr.sin_port));

                  // 将新接入的客户端文件描述符存放到数组中, 放入数组的-1的位置 ?
                  for (int i = 0; i < 1024; i++)
                  {
                        if (fd_array[i] == -1) // 找到空位才放
                        {
                              fd_array[i] = new_fd;
                              break; // 放完立刻跳出
                        }
                  }
            }

            // 2. 有客户端发送数据
            for (int i = 0; i < 1024; i++)
            {
                  char buf[1024] = {0};

                  // 判断 fd 是否为活跃状态 -- 有客户端发送数据
                  if (fd_array[i] != -1 && FD_ISSET(fd_array[i], &readfds))
                  {
                        bzero(buf, sizeof(buf)); // 清0

                        int ret = recv(fd_array[i], buf, sizeof(buf) - 1, 0);

                        if (ret > 0)
                        {
                              printf("接收到客户端%s的数据: %s\n", inet_ntoa(c_addr.sin_addr), buf);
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

            // recv(new_fd, buf, sizeof(buf), 0);  // 这两个是同一个动作的两种写法，效果完全一样 。

            // `read` 传给内核时 flags 恒为 0，等价于`recv(fd, buf, size, 0)` 。所以你注释掉`recv` 用`read` ，行为一模一样。
            // 平时 flags 填 0，两者无区别。但有些特殊操作 只有 recv 能干 ，比如：
            // flags                      作用
            // `MSG_DONTWAIT`             这一次读 不阻塞 ，没数据就立刻返回 -1（errno = EAGAIN）
            // `MSG_PEEK`                 偷看 数据但不取走，缓冲区里还留着，下次还能读
            // `MSG_WAITALL`              不读满 size 个字节不罢休

            // close(new_fd);
      }

      // 6. 关闭套接字
      close(server_fd);
      return 0;
}