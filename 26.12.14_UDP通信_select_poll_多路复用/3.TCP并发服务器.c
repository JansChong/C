#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

// 服务器端口号
#define SERVER_PORT 50000
#define SERVER_IP "192.168.63.71"

// 线程
void *server_recv_data(void *arg)
{
      // 接收到参数: 新连接的文件描述符 (void *)&new_fd
      int client_fd = *(int *)arg;

      // 5. 通信
      char recv_buf[1024] = {0};

      while (1)
      {
            bzero(recv_buf, sizeof(recv_buf));
            int ret = read(client_fd, buf, sizeof(buf));

            if (ret > 0)
            {
                  printf("接收到客户端的数据: %s\n", buf);
            }
            else if (ret == 0)
            {
                  printf("客户端断开");
                  break;
            }
      }

      close(fd);
      // 设置线程分离属性, 释放线程自动回收资源
}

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
            if (new_fd == -1)
            {
                  perror("客户端连接失败");
                  // return -1;
                  continue;
            }

            // 将参数 in 所指的网络二进制的数字转换成网络地址，然后将指向此"网络地址字符串"的指针返回
            printf("有客户端连接: client ip:%s, client port:%d\n", inet_ntoa(c_addr.sin_addr), ntohs(c_addr.sin_port));
            // 创建子线程
            pthread_tid tid;
            // new_fd 若为局部变量，主线程可能提前退出导致栈失效，建议用 malloc 或放到堆上
            pthread_create(&tid, NULL, server_recv_data, (void *)&new_fd);

            // 5. 通信 的代码放入子线程中
            // char buf[1024] = {0};
            // int ret = read(new_fd, buf, sizeof(buf));
            // if (ret > 0)
            // {
            //       printf("接收到客户端的数据: %s\n", buf);
            // }

            // recv(new_fd, buf, sizeof(buf), 0);  // 这两个是同一个动作的两种写法，效果完全一样 。

            // `read` 传给内核时 flags 恒为 0，等价于`recv(fd, buf, size, 0)` 。所以你注释掉`recv` 用`read` ，行为一模一样。
            // 平时 flags 填 0，两者无区别。但有些特殊操作 只有 recv 能干 ，比如：
            // flags                      作用
            // `MSG_DONTWAIT`             这一次读 不阻塞 ，没数据就立刻返回 -1（errno = EAGAIN）
            // `MSG_PEEK`                 偷看 数据但不取走，缓冲区里还留着，下次还能读
            // `MSG_WAITALL`              不读满 size 个字节不罢休
      }

      // 6. 关闭套接字
      close(new_fd);
      close(server_fd);
      return 0;
}