#include <iostream>

using namespace std; // 我要使用命名空间 std 内的所有内容 (也就是把std中的所有东西复制了一遍放到当前文件中)

namespace A
{
      int a = 10;
      int show(void)
      {
            printf("A::show\n"); // c++不支持, 导入stdio.h
            return 0;
      }
}

namespace B
{
      int a = 20;
      int show(void)
      {
            printf("B::show\n"); // c++不支持, 导入stdio.h
            return 0;
      }
}

using namespace A; // 我要使用命名空间 A 内的所有内容
using namespace B; // 我要使用命名空间 B 内的所有内容

using A::show; // 我只是使用命名空间 A 内的 show 这个函数
// using A::a; // 我只是使用命名空间 A 内的 a 这个变量


int main()
{
      // std::cout << "Hello World!" << std::endl;
      cout << "Hello World!" << endl; // 现在可以不使用 std:: 了

      // cout << a << endl; // 这里会报错, 因为命名空间 A 和 B 都有 a, 且都被 using 放出来了

      // show();  // 如果 只 using A::show, 不放AB命名空间, 可以执行
      // B::show();


      return 0;
}