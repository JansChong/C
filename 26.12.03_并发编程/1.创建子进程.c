#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(int argc, char const *argv[])
{

      // 名称
      //       fork - 创建子进程
      // 头文件
      //       #include <sys/types.h>
      //       #include <unistd.h>
      // 函数原型
      //       pid_t fork(void);

      // 返回值
      //       成功：子进程返回0，父进程返回子进程pid (大于0)
      //       失败：-1
      // 功能
      //       创建子进程
      // 注意事项
      //       父子进程共享代码段，不共享数据段
      //       父子进程执行顺序不确定
      //       父子进程的返回值不同
      //       父子进程的退出码不同
      //       父子进程的文件描述符表相同
      //       父子进程的进程号不同
      //       父子进程的进程组号相同
      //       父子进程的会话号相同
      //       父子进程的父进程号不同


      // -------------------------------------


      // 父进程
      printf("parent start\n");

      // 创建子进程
      pid_t pid = fork();
      printf("pid = %d\n", pid); // 一个输出, 打印两次，一次pid=12429, 一次pid=0 



      // 用判断来区分是父进程还是子进程, 否则进程开启会输出两次
      if (pid == -1)
      {
            perror("fork error");
            return 0;
      }
      // 子进程返回0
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
      // 父进程返回子进程pid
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