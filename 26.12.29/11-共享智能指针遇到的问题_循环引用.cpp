/**
 *
 */

#include <iostream>
#include <memory>
using namespace std;

class B;

class A
{
public:
      // shared_ptr<B> b; // 为了解决循环引用的问题, 在类内持有智能指针时, 使用弱智能指针 weak_ptr<B> b
      weak_ptr<B> b; // 弱指针:
      ~A()
      {
            cout << "A析构" << endl;
      }
}

class B
{
public:
      // shared_ptr<A> a; // 为了解决循环引用的问题, 在类内持有智能指针时, 使用弱智能指针 weak_ptr<A> a
      weak_ptr<A> a; // 弱指针: 提供了访客的通行证, 但是不会触发计数器 + 1
      // 特点: weak_ptr不能直接使用对象, 即不能直接用 -> 操作符,   使用之前要先 lock一下, 再使用->
      ~B()
      {
            cout << "A析构" << endl;
      }
};

int main()
{
      shared_ptr<A> ptra(new A);
      shared_ptr<B> ptrb = make_shared<B>();

      ptra->b = ptrb;
}

// 这个文件应该还有问题的