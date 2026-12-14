#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <arpa/inet.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

// 服务器端口号
#define server_PORT 50000
#define server_IP "192.168.63.1"

int main(int argc, char const *argv[])
{

      // 1. 创建套接字, 成功返回网络通信对象, 失败返回-1
      int client_fd = socket(AF_INET, SOCK_STREAM, 0);
      if (client_fd == -1)
      {
            perror("创建套接字失败");
            return -1;
      }

      // 2. connect 连接服务器

      // 定义 服务器的IP与端口 的结构体
      struct sockaddr_in s_addr;
      s_addr.sin_family = AF_INET;                   // ipv4
      s_addr.sin_port = htons(server_PORT);          // 本地端口转网络端口
      s_addr.sin_addr.s_addr = inet_addr(server_IP); // 设置IP地址 -- inet_addr() 参数cp所指的ip"字符串" 转换成网络所使用的二进制数字
      socklen_t len = sizeof(s_addr);                // 客户端地址的大小

      int ret = connect(client_fd, (struct sockaddr *)&s_addr, len);
      if (ret == -1)
      {
            perror("连接服务器失败");
            return -1; 
      }
      else
      {
            // 将参数 in 所指的网络二进制的数字转换成网络地址，然后将指向此"网络地址字符串"的指针返回
            printf("连接服务器成功: server ip:%s, server port:%d\n", inet_ntoa(s_addr.sin_addr), ntohs(s_addr.sin_port));
      }

#if 0
      char *buf[19] = {
          " *          _ooOoo_",
          " *         o8888888o",
          " *         88\".  \"88",
          " *         (| -_- |)",
          " *         O\\  =  /O",
          " *      ____/`---'\\____",
          " *.'  \\|     |//  `.",
          " *   /  \\|||  :  |||//  \\",
          " *  /  _||||| -:- |||||-  \\",
          " *  |   | \\  -  \\/\\/\\/ |   |",
          " *  | \\_|  ''---''  |   |",
          " *  \\.-\\__  `-`  ___/-. /",
          " * ___`..'  /--.--\\  `.. __",
          " *.\"\" '<  `.___\\_<|>_/___.'  >'\"\".",
          " * | | :  `- \\`.;\\ _ /`;./ - ` : | |",
          " * \\  \\ `-.   \\_ __\\ /__ _/.-` /  /",
          " *=====`-.____`-.___\\_____/___.-`____.-'======",
          " *    `=---='",
          " *  我发现如果多条消息在一瞬间发完, 服务器会把多条消息合并成一条数据: 周六讲的粘包问题",
      };

      for (int i = 0; i < 19; i++)
      {
            usleep(500000); // 0.5秒
            // sleep(1);
            send(client_fd, buf[i], strlen(buf[i]), 0); // 一次性发送多条数据, 会被合并成一条数据: 粘包问题
      }
#endif

#if 1
      while (1)
      {
            // 3. 通信
            char buf[1024] = {0};

            printf("请输入要发送的数据:\n");
            fgets(buf, 1024, stdin);

            // 发送数据
            // send(client_fd, buf, strlen(buf), 0);
            write(client_fd, buf, strlen(buf));  // 效果一样的， flags 为 0 时`send` 和`write`

            printf("发送给客户端的数据: %s\n", buf);
      }

#endif

      // 4. 关闭套接字
      close(client_fd);
      return 0;
}