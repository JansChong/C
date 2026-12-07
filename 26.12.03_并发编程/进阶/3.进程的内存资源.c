#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(int argc, char const *argv[])
{

    // 局部变量，在栈区分配了空间
    int value = 0;

    // 创建进程
    pid_t pid = fork();

    if (pid == 0) // 子进程
    {
        while (1)
        {
            printf("%d 子进程 val=%p : %d\n", getpid(), &value, value++);
            sleep(1);
        }
    }

    if (pid > 0) // 父进程
    {
        while (1)
        {
            printf("%d 父进程 val=%p : %d\n", getpid(), &value, value--);
            sleep(1);
        }
    }

    // 在运行程序时，两个进程的value值的地址是相同的，但是值的自增和自减却是互相独立的两个值
    // 具体原因看图片示意 08.进程fork以后的内存资源.png
    // 总之，父子进程的内存资源是相互独立的！ （如果需要交换数据，需要进程间的通信）



    // 一个进程复刻一个子进程的时候，会将自身几乎所有的资源复制一份，具体如下：
    // 父子进程的以下属性在创建之初完全一样：
    // A) 实际UID和GID，以及有效UID和GID。
    // B) 所有环境变量。
    // C) 进程组ID和会话ID。
    // D) 当前工作路径。
    // E) 打开的文件。
    // F) 信号响应函数。
    // G) 整个内存空间，包括栈、堆、数据段、代码段、标准IO的缓冲区等等。

    // 而以下属性，父子进程是不一样的：
    // A) 进程号PID。PID是身份证号码，哪怕亲如父子，也要区分开。
    // B) 记录锁。父进程对某文件加了把锁，子进程不会继承这把锁。
    // C) 挂起的信号。这是所谓“悬而未决”的信号，等待着进程的响应，子进程不会继承这些信号。

}