#include <netdb.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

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

      // 域名解析函数
      struct hostent *host = gethostbyname("www.bilibili.com");
      if (host == NULL)
      {
            printf("域名解析失败\n");
            return -1;
      }

      // 成功返回解析的结果: struct hostent * (结构体指针)
      printf("官方域名 %s\n", host->h_name); // 官方域名 h_name

      for (int i = 0; host->h_aliases[i]; i++)
      {
            printf("别名%d: %s\n", i + 1, host->h_aliases[i]); // h_aliases 别名字符串指针数组
      }

      for (int i = 0; host->h_addr_list[i]; i++)
      {
            printf("IP地址%d: %s\n", i + 1, inet_ntoa(*(struct in_addr *)host->h_addr_list[i])); // h_addr_list ip地址字符串指针数组 (ip是网络ip<二进制>, 需要转成主机ip<字符串>)
      }
}

// alapi.cn 免费api
// free-api.com 收集免费api的网站
// apis.netstart.cn 完整项目的api