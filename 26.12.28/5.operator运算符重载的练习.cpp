/*
    定义一个类，私有成员： int a; int b;
    要求： 对+ * 进行重载
    重载+： 两个对象相加，a相加，b相加
    重载*： 两个对象相乘，a相乘，b相乘
    通过友元函数：可以打印a和b的值
*/

#include <iostream>
using namespace std;

class Base
{
private:
      int a;
      int b;

public:
      Base(int a, int b) : a(a), b(b) {};
      Base() = default;
      ~Base() = default;

      Base operator+(const Base &n)
      {
            Base temp;

            temp.a = this->a + n.a;
            temp.b = this->b + n.b;

            return temp;
      }

      Base operator*(const Base &n)
      {
            Base temp;

            temp.a = this->a * n.a;
            temp.b = this->b * n.b;

            return temp;
      }

      void show_m()
      {
            cout << "a=" << a << endl;
            cout << "b=" << b << endl;
      }
};

int main()
{
      Base a(10, 2); // a10, b2
      Base b(3, 10); // a3, b10

      Base sum = a + b; // sum.a =  a.a + b.a  ;  sum.b = a.b + b.b;
      sum.show_m();     // a = 13, b = 12

      Base mul = a * b; // mul.a =  a.a * b.a  ;  mul.b = a.b * b.b;
      mul.show_m();     // a = 30, b = 20
}