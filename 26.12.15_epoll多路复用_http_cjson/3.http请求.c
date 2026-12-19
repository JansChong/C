#include <netdb.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include <unistd.h>
#include <sys/types.h>
#include <netinet/ip.h> /* superset of previous */
#include <strings.h>

int main()
{

#if 0
            Linux中域名解析的函数 ---------------- gethostbyname

#include <netdb.h>
            extern int h_errno;
            
            struct hostent *gethostbyname(const char *name);
            //参数就是域名,成功返回解析的结果,失败返回NULL
            struct hostent {
                  char  *h_name;            /* 官方域名 */
                  char **h_aliases;         /* 别名数组,以NULL结束 */
                  int    h_addrtype;        /* 地址类型 ipv4 ipv6 */
                  int    h_length;          /* 地址长度 */
                  char **h_addr_list;       /* ip地址(网络字节顺序ip),以NULL结束 */
            }

#define h_addr h_addr_list[0] /* 第一个ip地址 */
#endif

      // 域名解析函数 https://v1.hitokoto.cn/
      // https://v3.alapi.cn/api/dog
      struct hostent *host = gethostbyname("v3.alapi.cn");
      if (host == NULL)
      {
            printf("域名解析失败\n");
            return -1;
      }
      printf("IP地址: %s\n", inet_ntoa(*(struct in_addr *)host->h_addr_list[0]));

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
      s_addr.sin_family = AF_INET;                               // ipv4
      s_addr.sin_port = htons(80);                               // 本地端口转网络端口
      s_addr.sin_addr = *(struct in_addr *)host->h_addr_list[0]; // 设置IP地址 -- inet_addr() 参数cp所指的ip"字符串" 转换成网络所使用的二进制数字
      socklen_t len = sizeof(s_addr);                            // 客户端地址的大小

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

      // 3 写报文
      char *http_request = "GET /api/shici?token=7tvb55hitqfool2c01cxvkaipah1h0 HTTP/1.1\r\n" // 请求行: 路径带参数
                           "Host:v3.alapi.cn\r\n"                                             // 目标网站
                           "Connection:keep-alive\r\n"                                        // 保持连接不断开
                           "\r\n";                                                            // 空行: 头部结束

      ret = send(client_fd, http_request, strlen(http_request), 0);
      if (ret < 0)
      {
            perror("失败");
            return -1;
      }

      printf("发送请求成功\n");

      // 接收http响应报文
      char buf[1024 * 8 + 1] = {0}; // 留出一个 '\0'
      ret = recv(client_fd, buf, sizeof(buf) - 1, 0);

      if (ret < 0)
      {
            printf("接收响应报文失败\n");
            return -1;
      }
      else if (ret > 0)
      {
            // 收完后强制补\0（保险起见，哪怕初始化清了0也补上）
            buf[ret] = '\0';
      }
      printf("%s\n\n", buf);

      // 获取JSON数据
      // 1. 获取json数据的起始地址和末尾地址
      char *json_start = strchr(buf, '{');
      char *json_end = strrchr(buf, '}');
      if (json_end == NULL || json_start == NULL)
      {
            printf("获取json数据失败\n");
            return -1;
      }

      // 2. 计算json数据的大小
      int json_len = json_end - json_start + 1; // 数组的长度 = length - 1, 所以这里要+1, 作为数组的length

      // 3. TODO..获取纯JSON数据
      char json_data[json_len + 1];             // 留个 '\0'
      strncpy(json_data, json_start, json_len); // 字符串拷贝: 从字符串的起始位置, 拷贝json_len的字节数
      json_data[json_len] = '\0';
      printf("121212%s\n", json_data);

      return 0;
}

// alapi.cn 免费api
// free-api.com 收集免费api的网站
// apis.netstart.cn 完整项目的api