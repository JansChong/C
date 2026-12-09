#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
int main()
{
    // 父进程
    while (1)
    {
        printf("1.播放  2.暂停  3.继续 4.结束播放\n");
        int choice;
        scanf("%d", &choice);
        if (choice == 1)
        {
            // 创建子进程
            pid_t pid = fork();
            if (pid == 0) // 子进程
            {
                printf("开始播放\n");
                // 加载播放器进程 ,一直阻塞在音乐播放中,直到播放结束
                system("mplayer   rzdx.mp3");
                printf("播放结束\n");
                return 0; // 子进程结束
            }
        }
        if (choice == 2)
        {
            system("killall -SIGSTOP mplayer");
        }

        if (choice == 3)
        {
            system("killall -SIGCONT mplayer");
        }

        if (choice == 4)
        {
            system("killall -9 mplayer");
        }
    }
}