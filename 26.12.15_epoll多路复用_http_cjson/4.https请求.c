// 编译命令: `gcc https_client.c -o https_client -I/usr/local/opt/openssl@4/include -L/usr/local/opt/openssl@4/lib -lssl -lcrypto`
// 运行: `./https_client`

#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>
#include <openssl/ssl.h>     // 👈 新增: OpenSSL核心头文件
#include <openssl/err.h>     // 👈 新增: 错误打印

#define HOST_NAME "v3.alapi.cn"
#define TOKEN     "7tvb55hitqfool2c01cxvkaipah1h0"

int main()
{
    // ===== 第一阶段: TCP连接 (跟你之前写的完全一样!) =====
    struct hostent *host = gethostbyname(HOST_NAME);
    if (host == NULL) { fprintf(stderr, "DNS解析失败\n"); return -1; }

    int c_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (c_fd == -1) { perror("创建套接字失败"); return -1; }

    struct sockaddr_in s_addr;
    memset(&s_addr, 0, sizeof(s_addr));
    s_addr.sin_family = AF_INET;
    s_addr.sin_port = htons(443);   // 👈 HTTPS默认端口是443, 不是80!
    s_addr.sin_addr = *(struct in_addr *)host->h_addr_list[0];

    if (connect(c_fd, (struct sockaddr *)&s_addr, sizeof(s_addr)) == -1) {
        perror("连接失败");
        close(c_fd);
        return -1;
    }
    printf("TCP已连接(此时还没加密)\n");

    // ===== 第二阶段: TLS握手 (新内容!) =====
    SSL_library_init();              // 初始化OpenSSL

    // 创建"加密配置模板"
    SSL_CTX *ctx = SSL_CTX_new(TLS_client_method());
    if (ctx == NULL) { ERR_print_errors_fp(stderr); return -1; }

    // 创建SSL对象, 绑到我们的TCP套接字上
    SSL *ssl = SSL_new(ctx);
    SSL_set_fd(ssl, c_fd);

    // 👈 核心: 握手! 交换密钥+验证证书, 之后这条连接的数据全是密文
    if (SSL_connect(ssl) != 1) {
        ERR_print_errors_fp(stderr);
        return -1;
    }
    printf("TLS握手成功, 加密通道已建立\n\n");

    // ===== 第三阶段: 收发报文 (内容和以前一模一样, 只换了函数名) =====
    char request[1024];
    snprintf(request, sizeof(request),
            "GET /api/dog?token=%s HTTP/1.1\r\n"
            "Host: %s\r\n"
            "Connection: close\r\n"
            "\r\n",
            TOKEN, HOST_NAME);

    SSL_write(ssl, request, strlen(request));      // send → SSL_write

    char buf[4096];
    int n;
    while ((n = SSL_read(ssl, buf, sizeof(buf) - 1)) > 0) {   // recv → SSL_read
        buf[n] = '\0';
        printf("%s", buf);
    }

    // ===== 收尾 =====
    SSL_shutdown(ssl);    // 加密层告别
    SSL_free(ssl);
    close(c_fd);
    SSL_CTX_free(ctx);
    return 0;
}