#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>

#include <signal.h>  /* linux 信号的专属头文件 */

int main(int argc, char const *argv[])
{

    // 使用 ps -e 获取demo的进程id,  通过运行本程序时传递进程id参数,  然后通过kill函数发送信号

    // 获取到控制的进程id, atoi函数将字符串转换为整数
    int id = atoi(argv[1]);

    kill(id, SIGSTOP); // 进程暂停
    
    sleep(5);

    kill(id, SIGCONT); // 进程恢复
    
    sleep(5);

    kill(id, 9); // 杀戮进程

    return 0;

}