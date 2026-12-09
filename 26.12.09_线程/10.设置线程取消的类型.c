#include <stdio.h>


int main(int argc, char const *argv[])
{


    // 可以设置线程响应取消的类型

    // 取消类型有两种：
    // PTHREAD_CANCEL_ASYNCHRONOUS  立即响应
    // PTHREAD_CANCEL_DEFERRED  延迟响应， （延迟响应 需要遇到取消点(函数)才能被取消线程）

    // 默认是延迟响应，需要有取消点

}