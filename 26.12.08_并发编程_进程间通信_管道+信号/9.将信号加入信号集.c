#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>

int main(){
    // 1.创建信号集
    sigset_t set;

    // 2.清空信号集   （局部变量有随机值，信号也是一个数值，所以要清空）
    sigemptyset(&set);

    // 3.将信号加入信号集  (可以将多个信号加入信号集)
    sigaddset(&set, SIGINT);
    sigaddset(&set, SIGUSR1);
    
    // 4.判断是否加入成功
    if(sigismember(&set, 10) == 1){
        printf("加入成功\n");
    }else{
        printf("加入失败\n");
    }

    return 0;
}