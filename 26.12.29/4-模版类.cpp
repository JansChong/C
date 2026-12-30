
/**
 * 模板类: 用来生成一些相似的类, 类中的数据类型可以被T代替
 *
 * 因为普通类, 类中的属性/行为类型是固定的
 * 模版类把数据类型作为参数,这样就可以根据传入的数据类型 自动推导 并且实例化成对应的类
 *
 * template<typename T> // T是模板参数, 用来替代数据类型
 * class A{
 *
 * }
 */

#include <iostream>
using namespace std;

// template <typename T1, typename T2>
template <typename T1 = int, typename T2 = int>
class Base
{
private:
      T1 first;
      T2 second;

public:
      Base(T1 a, T2 b) : first(a), second(b) {}
      Base() = default; // delete?
      ~Base() = default;

      void show()
      {
            cout << first << " " << second << endl;
      }
};

int main()
{
      // Base t1(); // 报错: 没有参数 无法完成类型推导

      Base t2(10, 3.14); // 参数类型完成自动推导
      t2.show();

      Base<int, double> t3(3.14, 10);
      // Base<int, double> t3;
      // Base<int, double> t3 { };
      t3.show();

      // 指定类型 > 类型推导 > 默认类型
}