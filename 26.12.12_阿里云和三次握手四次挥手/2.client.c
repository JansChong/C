#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <arpa/inet.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

#include <signal.h> // signal / SIGPIPE / SIG_IGN
#include <netdb.h>  // struct addrinfo / getaddrinfo / gai_strerror

#define BUF_SIZE 1024

// 服务器端口号
// ngrok 的地址: 域名和端口分开写, 不要带 tcp://
#define NGROK_HOST "0.tcp.jp.ngrok.io"
#define NGROK_PORT "24636"

int main(int argc, char const *argv[])
{
      signal(SIGPIPE, SIG_IGN); // 服务器断开时别把自己搞死

      // 1. 创建套接字, 成功返回网络通信对象, 失败返回-1
      int client_fd = socket(AF_INET, SOCK_STREAM, 0);
      if (client_fd < 0)
      {
            perror("创建套接字失败");
            return -1;
      }

      // 1.5 解析域名 -> 拿到 IP 地址 (原本的代码只能解析ip地址, 不能解析域名)

      // hints = 查询条件单 （我想要什么类型的地址）
      // res = DNS给你的结果单 （查出来的地址，可能有好几条）
      struct addrinfo hints, *res;
      // 把条件单先擦干净（全部填 0） 。`hints` 是个结构体，如果你不清零，里面可能是上一段程序留下的垃圾值
      memset(&hints, 0, sizeof(hints)); 
      hints.ai_family = AF_INET;       // 我只要 IPv4 地址
      hints.ai_socktype = SOCK_STREAM; // 我只要 TCP 的地址

      // int ret = getaddrinfo(NGROK_HOST, NGROK_PORT, &hints, &res);
      // - 参数1 NGROK_HOST  = "0.tcp.jp.ngrok.io"  （域名）
      // - 参数2 NGROK_PORT  = "24636"  （注意： 必须是字符串 ，不是数字）
      // - 参数3 &hints  = 把条件单递进去
      // - 参数4 &res  = 让人家把结果单给你带回来
      int ret = getaddrinfo(NGROK_HOST, NGROK_PORT, &hints, &res);
      if (ret != 0)
      {
            printf("域名解析失败: %s (%s)\n", NGROK_HOST, gai_strerror(ret));
            close(client_fd);
            return -1;
      }

      // // 定义 服务器的IP与端口 的结构体
      // struct sockaddr_in s_addr;
      // s_addr.sin_family = AF_INET;                   // ipv4
      // s_addr.sin_port = htons(server_PORT);          // 本地端口转网络端口
      // s_addr.sin_addr.s_addr = inet_addr(server_IP); // 设置IP地址 -- inet_addr() 参数cp所指的网络地址"字符串" 转换成网络所使用的二进制数字
      // socklen_t len = sizeof(s_addr);                // 客户端地址的大小

      // 2. connect 连接服务器
      // int ret = connect(client_fd, (struct sockaddr *)&s_addr, len);
      ret = connect(client_fd, res->ai_addr, res->ai_addrlen);
      if (ret == -1)
      {
            perror("连接服务器失败");
            freeaddrinfo(res); // 补上
            return -1;
      }
      else
      {
            // 将参数 in 所指的网络二进制的数字转换成网络地址，然后将指向此"网络地址字符串"的指针返回
            // printf("连接服务器成功: server ip:%s, server port:%d\n", inet_ntoa(s_addr.sin_addr), ntohs(s_addr.sin_port));

            struct sockaddr_in *peer = (struct sockaddr_in *)res->ai_addr;
            printf("连接服务器成功: server ip:%s, server port:%d\n",
                   inet_ntoa(peer->sin_addr), ntohs(peer->sin_port));
            freeaddrinfo(res);
      }

      char send_buf[BUF_SIZE];
      char recv_buf[BUF_SIZE];
      while (1)
      {
            printf("> ");
            fflush(stdout); // 刷出缓冲区

            // 3. 通信
            memset(send_buf, 0, sizeof(send_buf));
            if (fgets(send_buf, sizeof(send_buf), stdin) == NULL)
            {
                  break; // EOF (Ctrl+D)
            }
            // 去掉末尾换行
            size_t len = strlen(send_buf);
            if (len > 0 && send_buf[len - 1] == '\n')
            {
                  send_buf[len - 1] = '\0';
                  len--;
            }
            if (len == 0)
                  continue; // 空行跳过
            if (strcmp(send_buf, "quit") == 0)
                  break; // 退出

            // 加上换行再发，方便服务端按行处理
            if (len > BUF_SIZE - 3)
                  len = BUF_SIZE - 3;
            send_buf[len] = '\n';
            send_buf[len + 1] = '\0';

            if (send(client_fd, send_buf, strlen(send_buf), 0) < 0)
            {
                  perror("send");
                  break;
            }

            // 接收服务器回显
            memset(recv_buf, 0, sizeof(recv_buf));
            ssize_t n = recv(client_fd, recv_buf, sizeof(recv_buf) - 1, 0);
            if (n <= 0)
            {
                  printf("[client] 服务器断开了连接\n");
                  break;
            }
            printf("[server 回显] %s", recv_buf);
      }

      // 4. 关闭套接字
      close(client_fd);
      printf("[client] 已断开连接\n");
      return 0;
}