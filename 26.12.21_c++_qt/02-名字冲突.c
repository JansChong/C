#include <stdio.h>

int main(int argc, char const *argv[])
{
      // c 不支持 同名的变量或函数 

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
}