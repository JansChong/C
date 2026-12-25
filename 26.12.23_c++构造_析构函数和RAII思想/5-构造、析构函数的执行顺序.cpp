#include <iostream>
using namespace std;

// 构造函数和析构函数都是不需要手动调用的, 在创建/销毁对象时自动调用

class A
{
public:
      A(int a) : a(a)
      {
            cout << "A的构造" << a << endl;
      }

      ~A()
      {
            cout << "~A的析构" << a << endl;
      }

private:
      int a;
};

A a1(1);
A a2(2);
A a3(3);
// 全局对象: 先构造的后析构, 先进后出

int main()
{
      
      A a1(1);
      A a2(2);
      A a3(3);
      // 栈对象: 先构造的后析构, 先进后出
      // A的构造1
      // A的构造2
      // A的构造3
      // ~A的析构3
      // ~A的析构2
      // ~A的析构1


      A *a1 = new A(1);
      A *a2 = new A(2);
      A *a3 = new A(3);
      delete a1;
      delete a2;
      delete a3;
      // 堆对象: 按顺序执行, 谁先释放就谁先析构
      return 0;

      
}