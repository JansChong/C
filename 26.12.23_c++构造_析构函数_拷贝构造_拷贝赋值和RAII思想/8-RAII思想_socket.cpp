#include <iostream>
extern "C"
{
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
}

using namespace std;

class Client
{
public:
      // 带参构造函数: 初始化列表 ip, port
      Client(string ip, int port) : ip(ip), port(port)
      {

            /**
             * int socket(int domain, int type, int protocol); 创建套接字
             * @param: domain, ipv4(AF_INET) 或 ipv6(AF_INET6)
             * @param: SOCK_STREAM, SOCK_STREAM 提供双向连续且可信赖的数据流，即 TCP。支持 OOB 机制，在所有数据传送前必须使用 connect() 来建立连接状态。
             *                      SOCK_DGRAM 使用不连续不可信赖的数据包连接，即 UDP。
             * @return 返回套接字描述符
             */
            socket_fd = socket(AF_INET, SOCK_STREAM, 0);
            if (socket_fd == -1)
            {
                  perror("socket");
            }

            // 2. 配置网络信息结构体 const sockaddr *
            struct sockaddr_in server_addr;
            server_addr.sin_family = AF_INET;                    // IPv4
            server_addr.sin_port = htons(port);                  // 端口号, htons() 16位主机字节序转换成网络字节序
            server_addr.sin_addr.s_addr = inet_addr(ip.c_str()); // ip地址: inet_addr() 将网络地址转成二进制的数字

            // 3. 连接服务器
            if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
            {
                  perror("connect");
            }
            else
            {
                  cout << "连接服务器成功" << endl;
            }
      }

      ~Client()
      {
            if (socket_fd != -1)
                  close(socket_fd); // 关闭套接字
      }

      // 发送消息
      void send_buf(string msg)
      {
            /**
             * 发送消息给目标服务器, 另一个是send( , , , 0);
             * @param:  socket_fd 套接字描述符
             * @param:  msg  要发送的string类型字符串, 这里c_str() 获取到字符串的指针
             * @param:  size 要发送的数据大小
             * @return
             */
            write(socket_fd, msg.c_str(), msg.size());
      }

private:
      int socket_fd; // 套接字描述符
      string ip;     // ip
      int port;      // 端口号
};

int main()
{
      Client jack("192.168.63.1", 8080);
      jack.send_buf("hello world");
      return 0;
}