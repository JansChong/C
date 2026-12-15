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
#include <poll.h>
// sys/teme
// sys/type

// 服务器端口号
#define SERVER_PORT 50000
#define SERVER_IP "192.168.63.71"

int main(int argc, char const *argv[])
{

      // 1. 创建套接字, 成功返回网络通信对象, 失败返回-1
      int s_fd = socket(AF_INET, SOCK_STREAM, 0);
      if (s_fd == -1)
      {
            perror("创建套接字失败");
            return -1;
      }

      // 2. 绑定服务器的IP和端口

      // 定义 服务器的IP与端口 的结构体
      struct sockaddr_in s_addr;
      s_addr.sin_family = AF_INET;                   // ipv4
      s_addr.sin_port = htons(SERVER_PORT);          // 本地端口转网络端口
      s_addr.sin_addr.s_addr = inet_addr(SERVER_IP); // 设置IP地址 -- inet_addr() 参数cp所指的网络地址"字符串" 转换成网络所使用的二进制数字

      // 绑定IP和端口
      int ret = bind(s_fd, (struct sockaddr *)&s_addr, sizeof(s_addr));
      // 返回值：成功则返回 0，失败返回 -1, 错误原因存于 errno 中
      if (ret == -1)
      {
            perror("绑定失败");
            return -1;
      }

      // 3. 开启监听
      ret = listen(s_fd, 5);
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

      // struct pollfd
      // {
      //       int fd;        /* file descriptor  需要监听的描述符 */
      //       short events;  /* requested events 需要监听的事件 */
      //       short revents; /* returned events  返回的事件*/
      // };

      // 定义一个pollfd结构体数组, 存放文件描述符
      struct pollfd fds[1024];

      // 初始化数组
      for (int i = 0; i < 1024; i++)
      {
            fds[i].fd = -1; 
            fds[i].events = 0; 
            fds[i].revents = 0;  // 返回结果存储在这里
      }

      // short events;
      //       POLLIN: 读就绪 👍
      //       POLLOUT: 写就绪
      //       POLLPRI: 异常就绪

      // 将s_fd 加入数组中监听
      fds[0].fd = s_fd;
      fds[0].events = POLLIN; // 监听 读就绪

      // ********************************

      // 4. 等待客户连接:
      struct sockaddr_in c_addr;      // 准备结构体 接收 客户端的地址
      socklen_t len = sizeof(c_addr); // 客户端地址的大小
      while (1)
      {
            // 调用poll函数 监听文件描述符数组 , 看数组中是否有活跃的文件描述符
            int ret = poll(fds, 1024, -1);
            //  返回值: 成功大于0  超时等于 0   失败-1
            if (ret == -1)
            {
                  perror("监听失败");
                  return -1;
            }
            else if (ret == 0)
            {
                  printf("timeout");
                  continue;
            }

            // 否则: 如果处理有活动的文件描述符 (socket有新连接)
            // 1. 有客户端连接

            // `&` 的本质是"掩码过滤" ——像验钞灯照一下，有那个印记就留下，没有就变 0。它 只回答"POLLIN 这一位有没有亮" ，完全不管其他位亮不亮。
            // revents = 16 = 0b 1 0 0 0 0 (6个信号 只有 POLLHUP 亮)
            // POLLIN  = 1  = 0b 0 0 0 0 1 
            // ─────────────────────────────────────────────────────────────────────
            // & 的结果      = 0b 0 0 0 0 0 = 0 ✅ 结果是 0 → POLLIN 没亮，正确排除
            if (fds[0].revents & POLLIN) // fds[0].revents是返回的事件, 如果和POLLIN(读就绪) 位与(&) 为真, 即活跃, 此时fds[0].fd是s_fd(socket套接字描述符), s_fd活跃表示有新连接
            {
                  // 新连接的 客户端fd
                  int new_fd = accept(s_fd, (struct sockaddr *)&c_addr, &len);

                  if (new_fd == -1)
                  {
                        // 其他的才是真错误
                        perror("客户端连接失败");
                        continue;
                  }
                  // 将参数 in 所指的网络二进制的数字转换成网络地址，然后将指向此"网络地址字符串"的指针返回
                  printf("有客户端连接: client ip:%s, client port:%d\n", inet_ntoa(c_addr.sin_addr), ntohs(c_addr.sin_port));

                  // 遍历数组每一项
                  for (int i = 0; i < 1024; i++)
                  {
                        // 将新接入的客户端文件描述符存放到数组中, 放入数组的-1的位置 
                        if (fds[i].fd == -1)
                        {
                              fds[i].fd = new_fd;
                              fds[i].events = POLLIN;  // 监听这个客户端的可读事件
                              break; //一个新连接插入一次
                        }
                  }
            }

            // 2. 遍历所有数组, 看看有没有客户端发送新数据 (0是s_fd有没有新连接, 1以后有没有新数据发过来)
            for (int i = 1; i < 1024; i++)
            {
                  char buf[1024] = {0};

                  // 判断 fd 是否为活跃状态 -- 有客户端发送数据
                  // fds[i].revents(返回的事件) 和 POLLIN(读就绪) 位与(&) 为真, 即活跃
                  if (fds[i].fd != -1 && (fds[i].revents & POLLIN)) 
                  {
                        bzero(buf, sizeof(buf)); // 清0

                        int ret = recv(fds[i].fd, buf, sizeof(buf), 0);

                        if (ret > 0)
                        {
                              printf("接收到客户端%s的数据: %s\n", inet_ntoa(c_addr.sin_addr), buf);
                        }
                        else if (ret == 0)
                        {
                              printf("客户端断开连接\n");
                              close(fds[i].fd); // 释放文件描述符
                              fds[i].fd = -1;   // 数组中的重新赋值为-1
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
      close(s_fd);
      return 0;
}