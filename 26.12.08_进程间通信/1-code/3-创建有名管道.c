#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>

int main()
{
    int ret = mkfifo("/home/gec/fifo", 0777);
    if (ret == -1)
    {
        perror("mkfifo error");
        return 0;
    }
}