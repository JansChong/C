#include <stdio.h>


void *routine(void *arg)
{
    // 在子线程中调用函数

    // 强制将自身设置为分离状态
    pthread_detach(pthread_self());

    // ...
}



int main(int argc, char const *argv[])
{



}