#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define SERVER_PORT 50000
#define SERVER_IP "192.168.63.71"

int main(int argc, char const *argv[])
{
      // 创建socket连接
      int server_fd = socket(AF_INET, SOCK_STREAM, 0);
      if (server_fd == -1)
      {
            perror("创建套接字失败");
            return -1;
      }

      // 服务器需要绑定自己的ip和端口号
      struct sockaddr_in s_addr;
      s_addr.sin_family = AF_INET;                   // 地址族  IPV4
      s_addr.sin_port = htons(SERVER_PORT);          // ip地址字符串 转 网络地址(二进制)
      s_addr.sin_addr.s_addr = inet_addr(SERVER_IP); // 端口号 转 网络端口

      // 服务器 需要 绑定自己的ip和端口号
      int ret = bind(server_fd, (struct sockaddr *)&s_addr, sizeof(s_addr));
      if (ret == -1)
      {
            perror("绑定失败");
            return -1;
      }

      // listen 开启监听
      ret = listen(server_fd, 5);
      if (ret == -1)
      {
            perror("监听失败");
            return -1;
      }
      printf("监听中, 等待客户端连接\n");

      // fcntl函数: 操作文件描述符的系统调用‌，主要功能包括复制描述符、设置文件状态标志（如非阻塞模式）以及管理文件锁，头文件为<fcntl.h>
      /**
       * fcntl(int fd, int cmd, ... [arg] );
       * @param fd 欲设置的文件描述符
       * @param cmd 欲操作的指令 => F_DUPFD（复制描述符）、F_GETFD（获取描述符标志）、F_GETFL（获取状态标志）、 F_SETFL（设置状态标志）、F_SETLK（设置文件锁）等
       */

      // F_GETFL（获取状态标志）, 这里获取到的是套接字socket的文件描述符, 默认的状态是阻塞的(O_APPEND)
      long state = fcntl(server_fd, F_GETFL);
      // F_SETFL（设置状态标志）将状态设置为 非阻塞(O_NONBLOCK)
      state |= O_NONBLOCK;
      // F_SETFL 配合 O_NONBLOCK 标志，使文件 I/O 操作不阻塞进程
      fcntl(server_fd, F_SETFL, state);
      // 因为将socket的server_fd设置成非阻塞的, 所以 server_fd 下的 accept(新连接) 会一直执行, 不阻塞

      
      // 存储 新连接的文件描述符 的数组
      int fd_array[1024];
      // 文件描述符是>=0的值, 防止有乱码, 初始化为-1
      memset(fd_array, -1, sizeof(fd_array));
      // 新连接的最大个数
      int fd_index = 0;

      // 用于获取客户端IP和客户端端口的结构体, 在 accept 新连接中可以用这个结构体作为参数, 拿到客户端的信息
      struct sockaddr_in c_addr;
      // accept的第三个参数: 客户端信息结构体的大小
      socklen_t len = sizeof(c_addr);

      while (1)
      {
            // int accept(int sockfd, struct sockaddr *addr, int *addrlen);
            // 说明:  用来接受参数 sockfd 的 socket 连线。
            // 参数:  
            // sockfd 的 socket 必须先经 bind()、listen() 函数处理过，
            // 当有连线进来时 accept() 会返回一个新的 socket 处理代码 --，往后的数据传送与读取就是经由新的 socket 处理，
            // 原来参数 sockfd 的 socket 能继续使用 accept() 来接受新的连线要求。
            // 连线成功时，参数 addr 所指的结构体会被系统填入远程主机的地址数据，
            // 参数 addrlen 为 scokaddr 的结构体长度。

            // 有新客户端连接(创建的socket描述符, 客户端信息结构体, 客户端信息结构体长度)
            int new_fd = accept(server_fd, (struct sockaddr *)&c_addr, &len);
            if (new_fd == -1)
            {
                  // 这里要注意: 
                  // 原本 server_fd 的 accept 是阻塞式的, 但是在 55行 - 59行 将 server_fd 设置为非阻塞的了
                  // 原本没有连接时,accept会阻塞;  
                  // 现在没有连接时,accept会返回-1导致不断进入这个if语句 并且返回EAGAIN(error Again再试一次) 和 EWOULDBLOCK(Error WOULD BLOCK如果是阻塞式的话这里应该卡住) 错误码
                  // 所以排除掉 EAGAIN 和 EWOULDBLOCK 就是真正的连接失败
                  if (errno != EAGAIN && errno != EWOULDBLOCK)
                  {
                        perror("客户端连接失败");
                        continue;
                  }
            }
            else
            {
                  // inet_ntoa() 将网络ip 解析成 本地ip地址字符串
                  // ntohs() 将网络端口 解析成 本地的端口
                  printf("有客户端连接: client ip:%s, client port:%d\n", inet_ntoa(c_addr.sin_addr), ntohs(c_addr.sin_port));

                  // 这里将有效的新连接new_fd也设置成非阻塞的, 所以new_fd下的read也是非阻塞的了, 看最底下的注释
                  long state = fcntl(new_fd, F_GETFL);
                  state |= O_NONBLOCK;
                  fcntl(new_fd, F_SETFL, state);

                  // 将新连接的文件描述符new_fd添加到数组中, 方便遍历读取每一个new_fd中的新消息
                  fd_array[fd_index++] = new_fd;
            }

            // 遍历读取每一个new_fd中的新消息
            for (int i = 0; i < fd_index; i++)
            {
                  char buf[1024] = {0};
                  // 读取 fd_array[i] 的新消息, 因为new_fd非阻塞, 所以每一个fd_array[i]的recv会一直执行
                  int ret = recv(fd_array[i], buf, strlen(buf), 0);

                  // 这里踩过坑: 
                  if (ret > 0)
                  {
                        printf("接收到客户端%s的数据: %s\n", inet_ntoa(c_addr.sin_addr), buf);
                  }
                  else if (ret == 0)
                  {
                        // ret为0是 “客户端退出连接”!!! 不是接收到0字节的数据
                        printf("客户端断开连接\n");
                        close(fd_array[i]);
                  }
                  // 小于1, 连接出错
            }
      }


      close(server_fd);
      return 0;
}


#if 0
      因为将socket的server_fd设置成非阻塞的, 所以 server_fd 下的 accept(新连接) 会一直执行, 不阻塞
      同理, 将新连接的new_fd设置成非阻塞的, 所以 new_fd 下的 read/recv (读取数据) 也会一只读, 不阻塞

      这个代码跑起来, CPU的占用率会直接拉满, 因为所有的阻塞代码都变成非阻塞的, 而且用死循环一直读取数据
      这个代码实际上不如双重循环嵌套 + 阻塞式:  外循环处理新连接, 内循环处理这个新连接的新消息, 当没有新连接或者新消息时, 阻塞式的代码不会让死循环一直执行下去
#endif 
