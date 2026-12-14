/*
 * client.c  —— 运行在 Mac 上的 TCP 客户端
 * 编译:  gcc client.c -o client
 * 运行:  ./client 192.168.1.100 8888     (直连 Ubuntu 局域网 IP)
 *        ./client 公网IP 公网端口          (走内网穿透)
 *
 * 说明:
 *   - 连接成功后，在终端输入一行文字回车，就会发给服务器
 *   - 服务器会把同样的内容回显回来，客户端收到后打印出来
 *   - 输入 quit 退出客户端
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    if (argc < 3) {
        printf("用法: %s <服务器IP或域名> <端口>\n", argv[0]);
        printf("示例: %s 192.168.1.100 8888\n", argv[0]);
        printf("      %s 0.tcp.jp.ngrok.io 24636\n", argv[0]);
        return 1;
    }

    const char *server_host = argv[1];
    const char *port_str    = argv[2];

    // 1) 用 getaddrinfo 解析地址（支持 IP 和域名）
    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family   = AF_INET;        // 只用 IPv4
    hints.ai_socktype = SOCK_STREAM;    // TCP

    int ret = getaddrinfo(server_host, port_str, &hints, &res);
    if (ret != 0) {
        printf("地址解析失败: %s (%s)\n", server_host, gai_strerror(ret));
        return 1;
    }

    // 2) 创建 socket 并连接
    int sock_fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sock_fd < 0) {
        perror("socket");
        freeaddrinfo(res);
        return 1;
    }

    printf("[client] 正在连接 %s:%s ...\n", server_host, port_str);
    if (connect(sock_fd, res->ai_addr, res->ai_addrlen) < 0) {
        perror("connect");
        printf("[client] 连接失败，请检查:\n");
        printf("  1) 服务器是否已启动并监听该端口\n");
        printf("  2) 防火墙是否放行了该端口\n");
        printf("  3) 内网穿透是否已配置并映射到该端口\n");
        close(sock_fd);
        freeaddrinfo(res);
        return 1;
    }
    freeaddrinfo(res);
    printf("[client] 连接成功！输入文字回车发送，输入 quit 退出。\n");

    char send_buf[BUF_SIZE];
    char recv_buf[BUF_SIZE];

    // 4) 循环: 读用户输入 -> 发送 -> 接收回显
    while (1) {
        printf("> ");
        fflush(stdout);

        memset(send_buf, 0, sizeof(send_buf));
        if (fgets(send_buf, sizeof(send_buf), stdin) == NULL) {
            break;   // EOF (Ctrl+D)
        }

        // 去掉末尾换行
        size_t len = strlen(send_buf);
        if (len > 0 && send_buf[len - 1] == '\n') {
            send_buf[len - 1] = '\0';
            len--;
        }

        if (len == 0) continue;                    // 空行跳过
        if (strcmp(send_buf, "quit") == 0) break;  // 退出

        // 加上换行再发，方便服务端按行处理
        send_buf[len]     = '\n';
        send_buf[len + 1] = '\0';

        if (send(sock_fd, send_buf, strlen(send_buf), 0) < 0) {
            perror("send");
            break;
        }

        // 接收服务器回显
        memset(recv_buf, 0, sizeof(recv_buf));
        ssize_t n = recv(sock_fd, recv_buf, sizeof(recv_buf) - 1, 0);
        if (n <= 0) {
            printf("[client] 服务器断开了连接\n");
            break;
        }
        printf("[server 回显] %s", recv_buf);
    }

    close(sock_fd);
    printf("[client] 已断开连接\n");
    return 0;
}
