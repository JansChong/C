#include <stdio.h>
#include <unistd.h>

int main(int argc, char const *argv[])
{

      // 父进程
      // printf("parent start\n");

      // 创建子进程
      pid_t pid = fork();

      // 用判断来区分是父进程还是子进程, 否则进程开启会输出两次
      if (pid == -1)
      {
            perror("fork error");
            return 0;
      }
      else if (pid == 0)
      {
            // 子进程专属代码块

            // 子进程开始
            printf("child start\n");

            while (1)
            {
                  printf("child abc\n");
                  sleep(1);
            }
      }
      else
      {
            // 父进程专属代码块
            printf("parent get child pid = %d\n", pid);
            while (1)
            {
                  printf("parent 123\n");
                  sleep(1);
            }
      }
}