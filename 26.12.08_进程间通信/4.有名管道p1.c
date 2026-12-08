#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

int main()
{

    // 头文件
        // #include <unistd.h>
    // 函数原型
        // int access(const char * pathname, int mode);
    // 说明：access() 会检查是否可以读/写某一已存在的文件。参数 mode 有几种情况组合，R_OK、W_OK、X_OK 和 F_OK。R_OK、W_OK 与 X_OK 用来检查文件是否具有读取、写入和执行的权限。F_OK 则是用来判断该文件是否存在。由于 access() 只作权限的核查，并不理会文件形态或文件内容，因此，如果一目录表示为“可写入”，表示可以在该目录中建立新文件等操作，而非意味此目录可以被当做文件处理。例如，你会发现 DOS 的文件都具有“可执行”权限，但用 execve() 执行时则会失败。
    // 返回值：若所有欲查核的权限都通过了检查则返回 0 值，表示成功，只要有一权限被禁止则返回 -1。


    // 什么是有名管道: 有名管道文件就是一个有名字的管道文件,在linux下,所有的进程都可以看到这个文件, 所以有名管道的作用范围是整个linux系统下的任意两个进程
    // 有名管道的创建: mkfifo("管道文件名", 权限),  man手册3
    // 头文件
        // #include <sys/types.h>
        // #include <sys/stat.h>
    // 函数原型
        // int mkfifo(const char *pathname, mode_t mode);
    // 说明：mkfifo() 会依参数 pathname 的名称建立一个新的 FIFO 文件，而参数 mode (比如0777权限) 则为该 FIFO 文件的权限 (mode 的设置请参考 chmod(2))。另外，如果 FIFO 文件系统中已存在同名的文件，则 mkfifo() 会失败返回，并返回 EEXIST 错误代码。
    // 返回值：成功则返回 0，失败返回 -1，错误原因存于 errno。


    // 判断有名管道文件是否存在, 0表示成功, -1表示失败
    if (access("/home/jc/fifo", F_OK) != 0)
    {
        // 不存在则创建
        
        // 1.创建有名管道  (在家目录下创建一个fifo文件, 在创建之前最好先判断一下这个文件是否存在, 存在则直接用(无法继续创建), 不存在则创建)
        // mkfifo("管道文件名", 权限)
        int ret = mkfifo("/home/jc/fifo", 0777);
        if (ret == -1)
        {
            perror("mkfifo error");
            return -1;
        }
    }

    // 2.打开有名管道
    // open("管道文件名", O_RDWR )
    int fd = open("/home/jc/fifo", O_RDWR);
    if (fd == -1)
    {
        perror("open failed");
    }

    // 3. 写入数据
    char buf[1024] = {0};
    while (1)
    {
        // 清0
        bzero(buf, sizeof(buf));
        printf("p1要发送的数据 buf = ");
        // 键盘输入
        scanf("%s", buf);
        // 写入管道文件
        write(fd, buf, strlen(buf));

        // 退出
        if (strcmp(buf, "exit") == 0)
        {
            break;
        }
    }

    // 4.关闭管道
    close(fd);
    return 0;
}