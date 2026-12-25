#include <iostream>

// 涉及 c语言的文件, 写到 extern "C" 中
extern "C"
{
#include <stdio.h>
}

// C++ 支持两个函数名字一样, 实现的功能不一样

// 命名空间: 解决名字冲突
// 语法: 关键字: namespace 名字{内容}
namespace A
{
      int a = 10;
      int show(void)
      {
            printf("A::show\n"); // c++不支持printf, 导入stdio.h
            return 0;
      }
}

namespace B
{
      int a = 20;
      int show(void)
      {
            printf("B::show\n"); // c++不支持printf, 导入stdio.h
            return 0;
      }
}

// 主函数
int main(void)
{
      // show(); // 调用函数 --> 函数找不到,报错
      A::show(); // 调用函数 --> 成功
      B::show(); // 调用函数 --> 成功

      // printf("A::a = %d\n", a); // 不知道使用哪一个的a --> 报错
      printf("A::a = %d\n", A::a); // 成功 10
      printf("B::a = %d\n", B::a); // 成功 20
 
      // c++的输出语句 --> cout 在命名空间std中, 语法: std::cout
      std::cout << "hello world" << '\n';
      std::cout << A::a << '\n';             // 10
      std::cout << B::a << std::endl;        // 20 --> endl 等价于 '\n'
      std::cout << A::a + B::a << std::endl; // 支持运算

      return 0;
}