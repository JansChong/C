/**
 * int *p = new int[10];
 * delete [] p;
 * 我们期望：
 * 1. 这个指针要存放在类中
 * 2. 借助RAII思想，自动申请/释放资源
 * 3. 使用对象里面的这个指针，我们不想再借助对象来调用
 *
 * 一个核心思想:
 * 普通指针:  程序员自己管理内存。  new int[];  需要手动delete; 容易内存泄漏
 * 智能指针:  C++ 帮你自动管理内存生命周期。 利用对象的RAII思想
 */

#include <iostream>
using namespace std;

template <typename T>
class Base
{
private:
      T *p;

public:
      // 智能指针(一个概念):  直接使用对象操作类 t[0], 自动申请、自动释放, 大概实现如下:

      Base() { p = new T[10] }; // 固定的类型 的空间
      // Base(T *ptr) : p(ptr) { } // 将类型的决定权给用户

      ~Base() { delete[] p; };
      // 运算符重载  返回指针p指定下标的引用
      T &operator[](int i) { return *(p + i); }
};

int main()
{
      Base<int> t; // 调用构造函数, 创建了 new int[10]

      // *(t.p + 0) = 10; // t.p[0] = 10;
      t[0] = 10; // 类内运算符重载

      // 当t退出时, 析构会自动 delete p;

      // 拷贝构造函数 -- 浅拷贝 -- double free
      // Base t2 = t;

      // 独占智能指针: 指针只能由一个对象持有, 不允许拷贝构造
}