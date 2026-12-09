#include <stdio.h>


int main(int argc, char const *argv[])
{


    // 主线程执行完

    // 但是用代码阻塞，不让进程结束

    // 此时子进程还在执行，

    // 可以使用 pthread_cancel 取消掉子线程


    // 取消之后，可以使用join释放线程资源， 而join会阻塞，直到子线程确实结束(确实取消)
    // 但是cancel无法传递值, 所以join拿不到取消的值， join只能拿到exit中传递出来的值

}