/**
 * 定义一个模板类
 * 功能: 实现寻找最大值
 * 要求:
 *    1. 私有成员, T类型的变量 a,b
 *    2. 实现有参构造
 *    3. 写一个类内声明, 类外定义的成员函数: get_max
 */

#include <iostream>
using namespace std;

template <typename T1, typename T2>
class Base
{
private:
      T1 a;
      T2 b;

public:
      Base(T1 a, T2 b) : a(a), b(b) {}
      Base() = delete;
      ~Base() = default;

      // 类内声明 类外定义
      auto get_max();
};

template <typename T1, typename T2>
auto Base<T1, T2>::get_max()
{
      // cout << (this->a > this->b ? this->a : this->b) << endl;
      return (this->a > this->b ? this->a : this->b);
}

int main()
{
      Base<double, int> a(3.14, 2);
      cout << a.get_max() << endl;
}
