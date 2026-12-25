#include <iostream>

using namespace std; // 我要使用命名空间 std 内的所有内容 (也就是把std中的所有东西复制了一遍放到当前文件中)
// 把 std 下的名字引入到当前作用域

namespace A
{
      int a = 10;
      int show(void)
      {
            cout << "A::show" << endl;
            return 0;
      }
}

namespace B
{
      int a = 20;
      int show(void)
      {
            cout << "B::show" << endl;
            return 0;
      }
}

// using namespace A; // 我要使用命名空间 A 内的所有内容
// using namespace B; // 我要使用命名空间 B 内的所有内容

using A::a;    // 我只是使用命名空间 A 内的 a 这个变量
using A::show; // 我只是使用命名空间 A 内的 show 这个函数

int main()
{
      // std::cout << "Hello World!" << std::endl;
      cout << "Hello World!" << endl; // 现在可以不使用 std:: 了

      cout << a << endl;

      show(); // 如果 只 using A::show, 不放AB命名空间, 可以执行
      B::show();

      return 0;
}

/*
    命名空间的使用规则：
    1. using指令声明整个命名空间
        using namespace A;
    2. using声明命名空间内的某个成员
        using A::show;
*/



// 附录: 

// 1. **命名空间（最常见）**
// ```
// using namespace std;       // 把 std 下名字引入当前作用域
// using std::cout;           // 只引入单个名字
// ```

// 2. **类型别名（C++11，替代 typedef）**
// ```
// using MyInt = int;
// using Func = void (*)(int);
// ```

// 3. **继承里的 using 声明**
// 把父类的成员函数 / 名字带到子类，避免名字隐藏：
// ```
// struct Base { void foo(int); };
// struct Derived : Base {
//     using Base::foo;
// };
// ```