#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>

#include <signal.h>  /* linux 信号的专属头文件 */


#if 0


头文件
#include <sys/types.h>
#include <signal.h>

函数原型
int kill(pid_t pid, int sig);  传送信号给指定的进程

说明：kill() 可以用来送参数 sig 指定的信号给参数 pid 指定的进程。

参数 pid 有几种情况：
    pid>0 将信号传给进程识别码为 pid 的进程。
    pid=0 将信号传给和目前进程相同进程组的所有进程
    pid=-1 将信号广播传送给系统内所有的进程
    pid< -1 将信号传给进程组识别码为 pid 绝对值的所有进程

参数 sig 代表的信号编号可参考附录 D
返回值：执行成功则返回 0，如果有错误则返回 -1。


#endif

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