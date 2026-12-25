#include <iostream>
using namespace std;

// 构造函数和析构函数都是不需要手动调用的, 在创建/销毁对象时自动调用

class A
{
public:
      A()
      {
            p = new int(10); // 申请内存, 类似于malloc, 申请堆空间
            cout << "A的构造" << endl;
      }

      ~A()
      {
            delete p; // 释放内存
            cout << "~A的析构" << endl;
      }

private:
      int *p;
};

int main()
{
      // A a;
      // 退出之前会执行析构函数, 释放内存
      // return 0;

      // A b;  创建对象
      // A *a = &b; // 指针指向对象, 这个对象在栈上
      
      A *p = new A();  // new A() 创建对象, 并返回对象的指针, new 出来的对象在堆上
      delete p;       // delete 销毁对象, 释放堆上的内存, 此时会调用析构函数

      return 0;
}