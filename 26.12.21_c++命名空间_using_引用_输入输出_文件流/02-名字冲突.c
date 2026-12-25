#include <stdio.h>

// C语言是不允许出现两个相同名字的函数/变量的
int show(void)
{
      printf("A::show\n");
      return 0;
}

int show(void)
{
      printf("B::show\n");
      return 0;
}

int main() {}