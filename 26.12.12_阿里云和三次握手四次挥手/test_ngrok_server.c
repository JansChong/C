/*
 * server.c  —— 运行在 Ubuntu 虚拟机上的 TCP 回显服务器
 * 编译:  gcc server.c -o server
 * 运行:  ./server 8888          (监听 8888 端口)
 *
 * 说明:
 *   - 绑定 0.0.0.0，表示接受来自任意网卡的连接（局域网/穿透过来的都行）
 *   - 收到客户端发来的一行文本后，原样回显，然后等待下一行
 *   - 客户端断开后，服务器继续等下一个客户端连接
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    int port = 8888;                 // 默认监听端口
    if (argc >= 2) {
        port = atoi(argv[1]);        // 支持命令行传入端口
    }

    // 忽略 SIGPIPE，避免客户端断开后进程被信号杀掉
    signal(SIGPIPE, SIG_IGN);

    // 1) 创建监听用的 socket（TCP）
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket");
        return 1;
    }

    // 允许端口立即复用，避免"地址已被占用"的报错
    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // 2) 绑定到 0.0.0.0:port （所有网卡）
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr)); // memset() 会将参数 s 所指的内存区域前 n 个字节以参数 c 填入，然后返回指向 s 的指针。在编写程序时，若需要将某一数组作初始化，memset() 会相当方便。
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);   // 0.0.0.0
    addr.sin_port        = htons(port);

    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(listen_fd);
        return 1;
    }

    // 3) 开始监听
    if (listen(listen_fd, 5) < 0) {
        perror("listen");
        close(listen_fd);
        return 1;
    }

    printf("[server] 正在监听 0.0.0.0:%d，等待客户端连接...\n", port);

    // 4) 循环接受客户端连接
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        int conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (conn_fd < 0) {
            perror("accept");
            continue;
        }

        char ip_buf[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, ip_buf, sizeof(ip_buf));
        printf("[server] 新客户端连接: %s:%d\n", ip_buf, ntohs(client_addr.sin_port));

        // 5) 读取客户端数据并回显
        char buf[BUF_SIZE];
        while (1) {
            memset(buf, 0, sizeof(buf));
            ssize_t n = recv(conn_fd, buf, sizeof(buf) - 1, 0);

            if (n < 0) {
                perror("recv");
                break;
            } else if (n == 0) {
                printf("[server] 客户端断开连接\n");
                break;
            }

            printf("[server] 收到 %d 字节: %s", (int)n, buf);

            // 回显给客户端
            if (send(conn_fd, buf, n, 0) < 0) {
                perror("send");
                break;
            }
        }

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}
