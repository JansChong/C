#include <iostream>
using namespace std;

/**
 * 函数模版: 创建通用函数, 类型不固定
 * 由编译器根据传入的实参类型去自动推导, 生成对应类型的函数
 * 语法:
 * template<typename T1, typename T2, ... , typename Tn>
 *
 * 返回值类型可以推导, 也可以固定
 * int fun(T1 a, T2 b,  ..., Tn n){
 *    T1
 * }
 *
 * 1. template: 模版函数的关键字
 * 2. typename: 声明一个模版参数 (也可以用class)
 * 3. T: 通用数据类型, 代表的是任意类型
 */

template <typename T>
T func(T a, T b)   // 注意: 一个可以推导的类型, 不可以同时代表两层含义
{
      return a > b ? a : b;
}

template <typename T1, typename T2>
T1 test(T1 a, T2 b) // 定义两个不同类型, 可以同时代表两个不同的参数类型 或 完全相同的参数类型
{
      return a > b ? a : b;
}

int main()
{

      // 一个函数适配不同数据类型
      cout << func(10, 20) << endl;
      cout << func(3.14, 4.456) << endl;
      cout << func("hello", "world") << endl;

      // 一个可以推导的类型, 不可以同时代表两层含义, 报错; 
      // 除非声明时声明两个数据类型
      cout << test(10, 3.14) << endl; // 10
}