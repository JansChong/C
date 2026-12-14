#include <stdio.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <strings.h>

// 接收端的ip和端口号
#define SERVER_PORT 50000
#define SERVER_IP "192.168.63.1"

int main(int argc, char const *argv[])
{
      // 1. 创建套接字 SOCK_STREAM(TCP). SOCK_DGRAM(UDP)
      int c_fd = socket(AF_INET, SOCK_DGRAM, 0);
      if (c_fd < 0)
      {
            perror("创建UDP套接字失败");
            return -1;
      }

      // 2. 发送UDP数据包, 使用 UDP 协议则不需要经过连接操作
      // ssize_t sendto(int sockfd, // 套接字文件描述符
      //                const void *buf, // 指向要发送的数据内容
      //                size_t len, // 数据长度
      //                int flags, // 一般设为 0
      //                const struct sockaddr *dest_addr, // 指定欲传送的网络地址, 结构体 sockaddr 请参考 bind()
      //                socklen_t addrlen); // sockaddr 的结构长度
      // sendto() 用来将数据由指定的 socket 传给对方主机。
      // 返回值：成功则返回实际传送出去的字节数，失败返回 -1，错误原因存于 errno。

      // 要发送的数据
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
          " *         佛祖保佑       永无BUG",
      };

      // 接收端的ip地址
      struct sockaddr_in s_addr;
      s_addr.sin_family = AF_INET;                   // 地址族: ipv4
      s_addr.sin_port = htons(SERVER_PORT);          // 端口号: 把主机端口 转成 网络端口号
      s_addr.sin_addr.s_addr = inet_addr(SERVER_IP); // ip地址: 把主机ip 转成 网络ip号

      for (int i = 0; i < 19; i++)
      {

            // 清空
            // bzero(buf, sizeof(buf));
            // 输入
            // scanf("%s", buf)

            // 发送数据
            int ret = sendto(c_fd, buf[i], strlen(buf[i]), 0, (struct sockaddr *)&s_addr, sizeof(s_addr));
            if (ret < 0)
            {
                  perror("发送失败");
                  return -1;
            }
            else
            {
                  printf("发送成功\n");
            }
      }

      // 3. 关闭UDP通信
      close(c_fd);

      return 0;
}
