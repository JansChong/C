#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

int main()
{
    
    // 打开管道文件
    int fd = open("/home/jc/fifo", O_RDONLY);
    if (fd == -1)
    {
        perror("open failed");
    }

    // 读取数据
    char buf[1024] = {0};
    while (1)
    {
        bzero(buf, sizeof(buf));
        
        printf("p2要接收的数据 ");
        read(fd, buf, sizeof(buf)); // `read()` 默认是阻塞的, 管道里没数据时，会卡在这里等！
        // 可以用`O_NONBLOCK` 标志打开管道，这样`read()` 没数据时会 立刻返回 -1
        // p2 打开时加上非阻塞标志 int fd = open( "/home/jc/fifo" , O_RDONLY | O_NONBLOCK);
        // 此时需要判断 read的返回值时候为-1, 如果是-1, 则说明管道里没有数据, 可以选择等待或者退出

        printf("buf = %s\n", buf);

        // 接收到结束信号
        if (strcmp(buf, "exit") == 0){
            break;
        }
    }

    // 4. 关闭文件
    close(fd);
    return 0;
}