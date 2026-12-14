#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
# include <signal.h> // 加这个头文件

// 服务器端口号
#define SERVER_PORT 8888

// 服务器不需要知道自己的ip, 直接监听 0.0.0.0 所有的网卡, 即 htonl(INADDR_ANY);
// #define SERVER_IP "192.168.63.71"

int main(int argc, char const *argv[])
{
      signal(SIGPIPE, SIG_IGN); // 加这一行

      int port = SERVER_PORT; // 默认监听端口
      if (argc >= 2)
      {
            port = atoi(argv[1]); // 支持命令行传入端口
      }

      // 1. 创建套接字, 成功返回网络通信对象, 失败返回-1
      int server_fd = socket(AF_INET, SOCK_STREAM, 0);
      if (server_fd < 0)
      {
            perror("创建套接字失败");
            return -1;
      }

      // 端口复用: 允许端口立即复用，避免"地址已被占用"的报错
      int opt = 1;
      setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

      // 2. 绑定服务器的IP和端口

      // 定义 服务器的IP与端口 的结构体
      struct sockaddr_in s_addr;
      memset(&s_addr, 0, sizeof(s_addr));         // memset() 会将参数 s 所指的内存区域前 n 个字节以参数 c 填入，然后返回指向 s 的指针。在编写程序时，若需要将某一数组作初始化，memset() 会相当方便。
      s_addr.sin_family = AF_INET;                // ipv4
      s_addr.sin_addr.s_addr = htonl(INADDR_ANY); // 0.0.0.0
      s_addr.sin_port = htons(port);              // 本地端口转网络端口

      // 绑定IP和端口
      int ret = bind(server_fd, (struct sockaddr *)&s_addr, sizeof(s_addr));
      // 返回值：成功则返回 0，失败返回 -1, 错误原因存于 errno 中
      if (ret < 0)
      {
            perror("绑定失败");
            // 关闭 socket 文件
            close(server_fd);
            return -1;
      }

      // 3. 开启监听
      ret = listen(server_fd, 5);
      // 成功  0  失败  -1
      if (ret < 0)
      {
            perror("监听失败");
            // 关闭 socket 文件
            close(server_fd);
            return -1;
      }

      while (1)
      {
            // TODO.. 从这里到while循环之前:
            // a. 如果放入循环中, 可以不断有新的客户端连接进来, 但是每条客户端只能发送一条信息
            // b. 如果放在循环外, 则只能有一个客户端连接, 但是这个客户端可以不断发送信息
            printf("监听中, 等待客户端连接\n");

            // 4. accept 接收客户端链接请求
            struct sockaddr_in c_addr;      // 准备结构体 接收 客户端的地址
            socklen_t len = sizeof(c_addr); // 客户端地址的大小

            // accept函数返回和客户端连接的文件描述符, 后续的通信使用该文件描述符
            // 没有新连接会堵塞
            int new_fd = accept(server_fd, (struct sockaddr *)&c_addr, &len);
            if (new_fd < 0)
            {
                  perror("客户端连接失败");
                  continue;
            }
            else
            {
                  // 将参数 in 所指的网络二进制的数字转换成网络地址，然后将指向此"网络地址字符串"的指针返回
                  printf("有客户端连接: client ip:%s, client port:%d\n", inet_ntoa(c_addr.sin_addr), ntohs(c_addr.sin_port));

                  // ngrok内网穿透, 看一下能不能拿到ip
                  char ip_buf[INET_ADDRSTRLEN];
                  inet_ntop(AF_INET, &c_addr.sin_addr, ip_buf, sizeof(ip_buf));
                  printf("[server] 新客户端连接: %s:%d\n", ip_buf, ntohs(c_addr.sin_port));

                  //  ngrok内网穿透 拿到的客户端ip永远是127.0.0.1 
                  // 关键点： 真正跟你的 server 建立 TCP 连接的是 Ubuntu 本机上的 ngrok 程序 ，它连的是`localhost:8888` 。所以`accept()` 拿到的对端地址永远是自己家 ——`127.0.0.1` ，端口是个随机高位端口
            }

            // 5. 通信
            char buf[1024] = {0};
            // 持续通信
            while (1)
            {
                  memset(buf, 0, sizeof(buf));

                  ssize_t ret = read(new_fd, buf, sizeof(buf) - 1);
                  // recv(new_fd, buf, sizeof(buf), 0);  // 这两个是同一个动作的两种写法，效果完全一样 。

                  if (ret > 0)
                  {
                        printf("接收到客户端的数据: %s\n", buf);
                  }
                  else if (ret == 0)
                  {
                        printf("[server]: 客户端断开连接\n");
                        break;
                  }
                  else
                  {
                        perror("recv error");
                        break;
                  }

                  // 回显给客户端
                  if (send(new_fd, buf, ret, 0) < 0)
                  {
                        perror("send error");
                        break;
                  }
            }

            // `read` 传给内核时 flags 恒为 0，等价于`recv(fd, buf, size, 0)` 。所以你注释掉`recv` 用`read` ，行为一模一样。
            // 平时 flags 填 0，两者无区别。但有些特殊操作 只有 recv 能干 ，比如：
            // flags                      作用
            // `MSG_DONTWAIT`             这一次读 不阻塞 ，没数据就立刻返回 -1（errno = EAGAIN）
            // `MSG_PEEK`                 偷看 数据但不取走，缓冲区里还留着，下次还能读
            // `MSG_WAITALL`              不读满 size 个字节不罢休

            // 6. 关闭套接字
            close(new_fd);
      }

      close(server_fd);
      return 0;
}