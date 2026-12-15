#include <stdio.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <strings.h>

// 服务器端口号
#define SERVER_PORT 50000
#define SERVER_IP "192.168.63.71"

int main(int argc, char const *argv[])
{

      // 创建UDP

      // 1. 创建UDP套接字
      // IPV4, UDP通信, 0
      int s_fd = socket(AF_INET, SOCK_DGRAM, 0);
      if (s_fd < 0)
      {
            perror("创建UDP套接字失败");
            return -1;
      }

      // 2. 绑定自己的ip和端口号
      struct sockaddr_in s_addr;
      s_addr.sin_family = AF_INET;                   // 地址族: ipv4
      s_addr.sin_port = htons(SERVER_PORT);          // 端口号: 把主机端口 转成 网络端口号
      s_addr.sin_addr.s_addr = inet_addr(SERVER_IP); // ip地址: 把主机ip 转成 网络ip号

      // 文件描述符, 地址结构体, 结构体大小
      int ret = bind(s_fd, (struct sockaddr *)&s_addr, sizeof(s_addr));
      if (ret < 0)
      {
            perror("bind绑定失败");
            return -1;
      }

      // 3. 接收数据
      struct sockaddr_in c_addr;      // 接收发送端的ip
      socklen_t len = sizeof(c_addr); // 发送端ip结构体的大小
      printf("等待接收数据\n");

      char buf[1024];
      while (1)
      {
            bzero(buf, sizeof(buf));
            // 成功则返回接收到的字符数，失败则返回 -1，错误原因存于 errno 中
            ret = recvfrom(s_fd, buf, sizeof(buf) - 1, 0, (struct sockaddr *)&c_addr, &len);
            if (ret < 0)
            {
                  perror("recvfrom接收失败");
                  break;
            }

            // inet_ntoa 网络ip->主机ip。 ntohs 网络端口->主机端口
            printf("收到%s%d发送的数据: %s \n", inet_ntoa(c_addr.sin_addr), ntohs(c_addr.sin_port), buf);
      }
      // 4. 关闭套接字
      close(s_fd);

      return 0;
}
