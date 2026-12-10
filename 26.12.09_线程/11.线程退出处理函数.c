#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// 所谓 线程退出例程函数, 指的是线程即将退出时, 执行的函数 (遗言)
// 压栈函数需要和弹栈函数成对出现, 否则会有编译错误

#if 0
pthread_cleanup_push‌是 POSIX 线程库中用于注册线程退出时清理函数的宏‌，它和 pthread_cleanup_pop 必须成对使用，确保线程被取消或退出时能自动释放资源 。‌‌

📋 怎么定义和使用
‌函数原型‌：void pthread_cleanup_push(void (*routine)(void *), void *arg)，第一个参数是清理函数指针，第二个是要传递给清理函数的参数 。
‌配对规则‌：push 和 pop 必须在同一对大括号 {} 内成对出现，不能跨函数边界，因为它们是宏实现，展开后包含代码块 。
‌pop 参数含义‌：pthread_cleanup_pop(int execute) 中的 execute 参数决定是否执行清理函数，非 0 值会执行并弹出，0 值仅弹出不执行 。‌‌‌
如果只写 push 不写 pop，编译会报错，即使代码逻辑上不需要执行 pop 也必须补上 。‌‌‌

⏰ 什么时候会触发清理
‌线程主动退出‌：调用 pthread_exit() 时，所有注册的清理函数会按后进先出（LIFO）顺序自动执行 。
‌线程被取消‌：响应 pthread_cancel() 取消请求时，清理函数也会自动执行，但前提是线程有取消点 。
‌pop 参数非零‌：当调用 pthread_cleanup_pop(1) 时，栈顶的清理函数会立即执行 。

‌线程正常返回‌：如果线程函数通过 return 语句正常返回，清理函数不会被触发，这是和 pthread_exit 的重要区别 。‌‌
#endif

// 线程退出例程函数
void cancel_handler(void *arg)
{
      printf("取消处理函数\n");
}

void *my_thread(void *arg)
{
      pthread_cleanup_push(cancel_handler, NULL); // 第一个参数是 线程退出例程函数 指针，第二个是要传递给 该函数 的参数

      printf("子线程执行\n");
      sleep(3);

      // pthread_cleanup_pop(1); // 执行并弹出
      pthread_cleanup_pop(0); // 0 值仅弹出 不执行例程函数
      // push 和 pop 要在一个代码块中成对出现, 否则会报错
      return NULL;
}

int main(int argc, char const *argv[])
{

      // 创建子线程
      pthread_t tid;
      pthread_create(&tid, NULL, my_thread, NULL);

      sleep(5);

      int ret;
      void *retval;
      ret = pthread_join(tid, &retval);
      if (ret == 0)
      {
            printf("回收成功\n");
      }
      printf("回收的值是：%s\n", (char *)retval); // 段错误，因为子线程被取消了，所以子线程无退出值

      printf("主线程结束\n");
}