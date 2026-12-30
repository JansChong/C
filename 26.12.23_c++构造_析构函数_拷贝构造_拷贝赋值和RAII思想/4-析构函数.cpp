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
      // return 0; // 程序退出之前会执行析构函数, 释放内存

      // A b;  创建对象
      // A *a = &b; // 指针指向对象, 这个对象在栈上
      
      A *p = new A();  // new A() 创建对象, 并返回对象的指针, new 出来的对象在堆上
      // 运行时不手动delete：对象不会自动析构，造成内存泄漏;  此时: 程序退出后OS会回收内存，但不会自动调用该对象的析构函数

      delete p;       // delete 销毁对象, 释放堆上的内存, 此时会调用析构函数


      // 补充对比: 
      //  局部栈对象：离开作用域自动析构
      //  `new` 堆对象：必须 `delete p;` 才会调用析构 + 释放堆内存

      return 0;
}