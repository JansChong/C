#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>
#include <signal.h>

void my_handler(int signo){
    printf("捕获到信号 %d\n", signo);
    kill(getpid(), SIGKILL);
}

int main(int argc, char const *argv[])
{

    signal(SIGINT, my_handler);
    
    
    // 1.创建信号集
    sigset_t set;

    // 2.清空信号集   （局部变量有随机值，信号也是一个数值，所以要清空）
    sigemptyset(&set);

    // 3.将信号加入信号集
    sigaddset(&set, SIGINT); // 2号信号
    sigaddset(&set, SIGUSR1); // 10号信号

    // 4.将信号集设置为阻塞
    sigprocmask(SIG_BLOCK, &set, NULL);
    // 将指定的信号放到信号集里面，并且把信号集设置为阻塞, 在解除阻塞之前，信号集里面的信号都不会触发(都被阻塞)

    // 也就是说，即使有关闭或停止信号，本块代码一定会指定完，直到信号集解除阻塞，信号才会触发
    int count = 0;
    while(1){
        sleep(1);
        printf("count = %d\n", count++);
        if(count == 10){
            break;
        }
    }

    // 5.将信号集设置为非阻塞
    sigprocmask(SIG_UNBLOCK, &set, NULL);

    // 不让程序结束， 看看信号是否 阻塞和非阻塞
    while (1);

    return 0;
    
}