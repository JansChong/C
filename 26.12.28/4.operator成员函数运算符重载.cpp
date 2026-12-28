#include <iostream>
using namespace std;

class NewData
{
private:
      // 作为运算符的返回值
      int m;

public:
      NewData(int a) : m(a) {};
      NewData() = default;
      ~NewData() = default;

#if 0
      // 本函数返回int类型

      // 成员函数运算符重载 
      int operator+(const NewData &n)
      {
            return this->m + n.m;
      }

#else if 1
      // 本函数返回 NewData 类型
      // 成员函数运算符重载
      NewData operator+(const NewData &n)
      {
            NewData temp;
            temp.m = this->m + n.m;
            return temp;
      }
#endif;

      // 输出m的值
      void show_m()
      {
            // this.m 简写为 m,  this.可以被省略
            cout << "m的值为" << m << endl;
      }
};

int main()
{
      NewData a(3);
      NewData b(4);

      // 对自定义的数据类型操作, 返回int类型
      // int m = a + b;                  // 本质是 a.operator+(b), 两个操作数都是实例对象 => return 7
      // cout << "m的值为" << m << endl;  // m的值为7

      // 对自定义的数据类型操作, 返回指定的类型(NewData)
      NewData res = a + b; // 本质是 a.operator+(b), 两个操作数都是实例对象 => return NewData实例 类型
      res.show_m();        // m的值为7

      
      // a.operator+(b); 等价于 a + b
}