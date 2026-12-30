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
T func(T a)
{
      cout << "template func" << endl;
      return a;
}

int func(int a)
{
      cout << "int func(int a)" << endl;
      return a;
}

int main()
{

      func(10);   // 语法没有问题, 但是最终调用的是普通函数  (没有触发模版函数的推导)
      func(3.14); // 只能调用模板函数

      // 特性: 普通函数的优先级 高于 模板函数
}