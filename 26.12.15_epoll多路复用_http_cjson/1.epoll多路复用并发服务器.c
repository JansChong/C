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
#include <sys/epoll.h>
// sys/time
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
      memset(&s_addr, 0, sizeof(s_addr)); // 清空结构体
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
      // 一、创建epoll句柄 -- 返回红黑树的根节点的fd
      int epfd = epoll_create(1024);
      if (epfd == -1)
      {
            perror("epoll创建失败");
            return -1;
      }

      // 二、定义一个epoll_event结构体变量, 用来添加监听事件
      struct epoll_event evt;
      evt.events = EPOLLIN; // 只关注读
      evt.data.fd = s_fd;   // 监听socket套接字

      // 三、将s_fd添加到监听红黑树
      // int epoll_ctl(int epfd, int op, int fd, struct epoll_event *event);
      ret = epoll_ctl(epfd, EPOLL_CTL_ADD, s_fd, &evt);
      if (ret == -1)
      {
            perror("添加监听失败");
            return -1;
      } // 不像 select 那样返回“活跃个数”，它就是个“操作员”——你让它执行一次增删改操作，干完就回个 0，干不了就回 -1。

      // 定义一个结构体数组, 用于存放epoll_wait监听到的有活动的文件描述符
      struct epoll_event evts[1024]; // epoll_wait()会返回有多少文件描述符就绪, 只需要遍历这一些就绪的就可以了, 所以数组可以不用初始化

      // ********************************

      // 4. 等待客户连接:
      struct sockaddr_in c_addr;      // 准备结构体 接收 客户端的地址
      socklen_t len = sizeof(c_addr); // 客户端地址的大小
      while (1)
      {
            // int epoll_wait(根节点的fd, 存储活跃的结构体数组, 最大监听的数量(不能大于create时的数量), 设置超时时间);
            // 调用epoll_wait函数 监听文件描述符集合
            int nready = epoll_wait(epfd, evts, 1024, -1);
            // timeout = -1（你代码里的写法，服务器标配） 没事件时， 整个进程睡大觉 ，内核把它挂在等待队列上，CPU 占用接近 0%。直到有客户端连接/发数据，内核才把它叫醒。这是 事件驱动 的精髓——不干活时绝不浪费 CPU。
            // timeout = 0（轮询模式，小心用）没事件也马上返回0, timeout=0 的正确用途是 主循环还要干别的活 的场景
            // epoll_wait()会返回有多少文件描述符就绪, 只需要遍历这一些就绪的就可以了
            if (nready == -1)
            {
                  perror("监听失败");
                  return -1; // 客户端连接都监听不到, 直接退出
            }else if(nready == 0){
                  perror("监听超时");
            }

            // epoll_wait()会返回有多少文件描述符就绪, 只需要遍历这一些就绪的就可以了
            // 处理有活动的文件描述符
            for (int i = 0; i < nready; i++)
            {
                  // 有活动 &
                  if (evts[i].events & EPOLLIN)
                  {
                        // 1. 有客户端连接
                        if (evts[i].data.fd == s_fd)
                        {
                              // 新连接的 客户端fd
                              int new_fd = accept(s_fd, (struct sockaddr *)&c_addr, &len);
                              if (new_fd == -1)
                              {
                                    // 其他的才是真错误
                                    perror("客户端连接失败");
                                    continue; // 有一个客户端没监听到, 跳到下一个客户端
                              }
                              // 将参数 in 所指的网络二进制的数字转换成网络地址，然后将指向此"网络地址字符串"的指针返回
                              printf("有客户端连接: client ip:%s, client port:%d\n", inet_ntoa(c_addr.sin_addr), ntohs(c_addr.sin_port));

                              // 把新连接的客户端new_fd添加到监听红黑树 (写法跟 s_fd 类似), 写入之前要重新设定一下evt
                              evt.events = EPOLLIN; // 只关注读
                              evt.data.fd = new_fd;   // 监听新连接
                              ret = epoll_ctl(epfd, EPOLL_CTL_ADD, new_fd, &evt);
                              if (ret == -1)
                              {
                                    perror("添加new_fd监听失败");
                                    continue;
                              }
                        }
                        // 2. 某个 new_fd 有新消息
                        else
                        {
                              char buf[1024] = {0};
                              bzero(buf, sizeof(buf)); // 清0

                              ret = recv(evts[i].data.fd, buf, sizeof(buf), 0);
                              if (ret > 0)
                              {
                                    printf("接收到客户端%s的数据: %s\n", inet_ntoa(c_addr.sin_addr), buf);
                              }
                              else if (ret == 0)
                              {
                                    printf("客户端断开连接\n");

                                    // 将文件描述符从监听红黑树中移除
                                    ret = epoll_ctl(epfd, EPOLL_CTL_DEL, evts[i].data.fd, NULL);
                                    if(ret == -1){
                                          perror("new_fd删除失败");
                                          return 0; // 如果断开的连接 不能从红黑树中被移除, 最好退出程序, 否则红黑树能监听的new_fd数量会越来越少
                                    }
                                    close(evts[i].data.fd); // 释放文件描述符
                                    continue;
                              }
                              else
                              {
                                    perror("读取失败");
                                    continue;
                              }
                        }
                  }
            }

      }

      // 6. 关闭套接字
      close(s_fd);
      return 0;
}