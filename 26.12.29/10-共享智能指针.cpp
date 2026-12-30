/**
 * 共享智能指针:
 * 把堆空间比做一个房子, 一个房子可以有多个钥匙
 *
 * 如果房子只有一把钥匙: 独占式智能指针
 * 如果房子只有多把钥匙: 共享式智能指针
 *
 * 共享智能指针怎么确定这栋房间有多少把钥匙?
 * 内置了一个计数器, 记录有多少钥匙
 *
 * 操作逻辑:
 * 1. 每多一把钥匙, 计数器 + 1
 * 2. 每回收一把钥匙, 计数器 - 1
 * 3. 当计数器为0时, 自动触发回收堆空间的操作
 *
 * 问题: 如果计数器不归0, 堆空间就不会被回收
 */

#include <iostream>
#include <memory>
using namespace std;

class Base
{
public:
      Base() { cout << "Base构造" << endl; }
      ~Base() { cout << "Base析构" << endl; }
      void show() { cout << "Base::show()" << endl; }
};

int main()
{
      shared_ptr<Base> ptr(new Test);
      ptr->show();
      cout << "ptr的引用计数: " << ptr.use_count() << endl;

      shared_ptr<Base> ptr2 = ptr;
      cout << "ptr的引用计数: " << ptr.use_count() << endl;

      ptr2.reset();                                         // 回收共享指针ptr2
      cout << "ptr的引用计数: " << ptr.use_count() << endl; // 计数器减1

      ptr.reset();                                          // 回收共享指针ptr
      cout << "ptr的引用计数: " << ptr.use_count() << endl; // 计数器减1

      while(1); // 这里后面 看看会不会触发析构

      return 0;
}