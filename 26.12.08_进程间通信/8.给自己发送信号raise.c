#include <stdio.h>
#include <signal.h>
#include <unistd.h>

int main(int argc, char const *argv[])
{

    int i = 0;
    while (1)
    {
        i++;
        printf("i = %d\n", i);
        sleep(1);

        if (i == 10)
        {
            raise(9); // 给自己发送信号, 不需要进程id, 该函数内部会获取自己的进程id
        }
    }
}