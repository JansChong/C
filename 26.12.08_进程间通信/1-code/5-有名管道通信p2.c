#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main()
{
    // // 1. 创建有名管道
    // // 判断有名管道文件是否存在
    // if (access("/home/gec/fifo", F_OK) != 0) // 文件不存在
    // {
    //     // 创建有名管道
    //     int ret = mkfifo("/home/gec/fifo", 0777);
    //     if (ret == -1)
    //     {
    //         perror("mkfifo error");
    //         return 0;
    //     }
    // }

    // 2. 打开有名管道
    int fd = open("/home/gec/fifo", O_RDONLY);
    if (fd == -1)
    {
        perror("open error");
        return 0;
    }

    // 3. 读数据
    char buf[100] = {0};
    while (1)
    {
        bzero(buf, sizeof(buf));
        printf("p2接收的数据：");
        read(fd, buf, sizeof(buf));
        printf("%s\n", buf);
        if (strcmp(buf, "exit") == 0)
        {
            break;
        }
    }

    // 4. 关闭文件
    close(fd);
    return 0;
}