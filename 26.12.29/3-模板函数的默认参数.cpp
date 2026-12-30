#include <iostream>
using namespace std;

// c++函数 参数支持 默认值
void func(int a, int b = 25, int c = 30)
{
      cout << "func(int a)" << a << endl;
      cout << "func(int b)" << b << endl;
      cout << "func(int c)" << c << endl;
}

// 模版函数的类型 支持默认值
// 优先级: 如果能够推导出参数的数据类型, 优先使用推导出来的数据类型
template <typename T = int>
void t_func1(T a, T b)
{
      cout << "a =" << a << endl;
      cout << "b =" << b << endl;
}

// 由于函数没有参数, 所以没办法通过函数的参数类型推导T的数据类型, 此时使用默认类型 int
template <typename T = int>
void t_func2()
{
      T a;
      cin >> a;                   // 输入3.14
      cout << "a =" << a << endl; // 输出 3  int类型
}

// 可以在函数调用时, 显式指定数据类型
template <typename T = int>
void t_func3()
{
      T a;                        // 函数调用时, 显式指定数据类型(double), 会覆盖默认数据类型(int)
      cin >> a;                   // 输入3.14
      cout << "a =" << a << endl; // 输出 3.14
}

// (多个类型用逗号分隔)
template <typename T1 = char *, typename T2 = char *>
void t_func4()
{
      T1 a;
      T2 b;
      cin >> a >> b;                            // 输入3.14, 3
      cout << "a =" << a << " b =" << b << endl; // 输出 3(int)  3.00(double)
}

int main()
{
      // func(, 25); // 试过, 即使参数设置正确, 仍然不支持跳过

      func(20); // 所以参数需要按顺序设置 20 25 30

      t_func1(3.14, 5.67); // 即使模板函数默认类型是int, 但是参数自动推导(double double)的优先级高于默认类型

      t_func2(); // 没有参数则无法做类型推断,  使用默认类型int

      t_func3<double>(); // 显式指定数据类型(double), 会覆盖默认数据类型(int)

      t_func4<int, double>(); // 多个类型用逗号分隔
}
