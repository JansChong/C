#include <netdb.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h> /* See NOTES */
#include <unistd.h>
#include <strings.h>
#include <string.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/time.h>
#include <poll.h>
// #include <sys/epoll.h>
#include "cJSON.h"

int main()
{
    // 1.域名解析
    struct hostent *host = gethostbyname("api.k780.com");
    if (host == NULL)
    {
        printf("域名解析失败\n");
        return -1;
    }
    // printf("官方域名：%s\n", host->h_name);

    // // 获取别名
    // for (int i = 0; host->h_aliases[i]; i++)
    // {
    //     printf("别名%d：%s\n", i + 1, host->h_aliases[i]);
    // }

    // // 获取IP地址
    // for (int i = 0; host->h_addr_list[i]; i++)
    // {
    //     printf("IP地址%d：%s\n", i + 1, inet_ntoa(*(struct in_addr *)host->h_addr_list[i]));
    // }
    printf("IP地址：%s\n", inet_ntoa(*(struct in_addr *)host->h_addr_list[0]));

    // 2.创建TCP套接字
    int c_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (c_fd == -1)
    {
        perror("创建套接字失败");
        return 0;
    }
    // 2.连接服务器
    struct sockaddr_in s_addr;
    s_addr.sin_family = AF_INET;
    s_addr.sin_port = htons(80);
    s_addr.sin_addr = *((struct in_addr *)host->h_addr_list[0]);
    int ret = connect(c_fd, (struct sockaddr *)&s_addr, sizeof(s_addr));
    if (ret == -1)
    {
        perror("连接失败");
        return -1;
    }
    else
    {
        printf("连接服务器成功\n");
    }

    char *http_request = "GET /?app=weather.today&cityNm=上海&appkey=80060&sign=1be0917ea643e396176d56440460992a&format=json HTTP/1.1\r\n"
                         "Host:api.k780.com:80\r\n"
                         "Connection:keep-alive\r\n"
                         "\r\n";

    ret = send(c_fd, http_request, strlen(http_request), 0);
    if (ret < 0)
    {
        printf("发送请求失败\n");
        return -1;
    }

    printf("发送请求成功\n");

    // 接收HTTP响应报文
    char buf[1024];
    ret = recv(c_fd, buf, sizeof(buf), 0);
    if (ret < 0)
    {
        printf("接收响应报文失败\n");
        return -1;
    }

    // printf("%s\n", buf);

    // 获取json数据
    // 1.获取json数据的起始地址与末尾地址
    char *json_start = strchr(buf, '{');
    char *json_end = strrchr(buf, '}');
    if (json_end == NULL || json_start == NULL)
    {
        printf("获取json数据失败\n");
        return -1;
    }

    // 2.计算json数据的大小
    int json_len = json_end - json_start + 1;
    // 3.获取纯json数据
    char json_data[json_len + 1];
    strncpy(json_data, json_start, json_len);
    json_data[json_len] = '\0';
    // printf("%s\n", json_data);

    // json数据解析
    // 1.创建链表头指针
    cJSON *json_head = NULL;
    // 2.获取链表头节点的地址 (整个json对象)
    json_head = cJSON_Parse(json_data);
    if (json_head == NULL)
    {
        printf("解析失败\n");
        return -1;
    }

    // 在整个json对象中 拿到 result对象
    cJSON *result = cJSON_GetObjectItem(json_head, "result"); 
    if (result == NULL)
    {
        printf("获取results失败\n");
        return -1;
    }

    // 在result对象中 拿到 "citynm" 字段
    cJSON *city = cJSON_GetObjectItem(result, "citynm");
    if (city == NULL)
    {
        printf("获取city失败\n");
        return -1;
    }

    // 假设是字符串, 输出则需要用 valuestring 字段
    printf("city：%s\n", city->valuestring);

    // 获取天气
    cJSON *weather = cJSON_GetObjectItem(result, "weather");
    if (weather == NULL)
    {
        printf("获取weather失败\n");
        return -1;
    }
    printf("weather：%s\n", weather->valuestring);

    cJSON_Delete(json_head);

    return 0;
}