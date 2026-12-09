#include <stdio.h>

int main(int argc, const char *argv[])
{

    int i = 0;

    while (1)
    {
        printf("i = %d\n", i++);
        sleep(1);
    }
}