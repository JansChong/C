// 单目运算符的重载 主要控制符号的先后顺序, 比如 ++i 和 i++ 的输出是不一样的
// 单目运算符的重载,默认是前置运算符;  当添加哑元的时候,代表的是后置运算符

#include <iostream>
using namespace std;

class Base
{
private:
      int data;

public:
      Base(int data) : data(data) {};
      Base() = default;
      ~Base() = default;

#if 0
      // (++)单目运算符重载 默认 前置运算。(++i : 先运算++, 再赋值)
      Base operator++()
      {
            data += 1;
            return *(this); // this是一个指针, 指向当前的实例对象的地址, 这里解引用返回实例对象
      }
      // return *this 会拷贝一份新对象返回。
      // 可以单独写 ++obj；但不支持 ++(++obj) 这种连续自增，因为返回的是临时副本，修改的不是原来的对象。

#elif 1

      // (++)单目运算符重载 默认 前置运算。(++i : 先运算++, 再赋值)
      Base &operator++()
      {
            data += 1;
            return *(this); // this是一个指针, 指向当前的实例对象的地址, 这里解引用返回实例对象
      }
      // 直接返回当前对象本身的别名，没有拷贝。支持链式 ++(++obj)，符合内置类型 ++i 的原生行为。
#endif

      // (++)单目运算符重载 添加哑元(int) 后置运算。 (i++ : 先赋值, 再运算++)
      Base operator++(int)
      {
            // 创建一个旧值临时对象 (因为先赋值(临时), 再运算, 此时的值变成新值了)
            Base temp(*this); // 调用拷贝构造函数，把 *this 的数据复制一份给 temp

            // 然后再计算
            this->data += 1;
            // 先返回的 旧值临时对象
            return temp;
      }
      // 后置 i++ 本来就应该返回值，不能返回引用（因为返回的是旧值临时对象）。

      // 输出值
      void display()
      {
            cout << data << endl;
      }

      // 顺便加一个简易的 按位取反(~) 运算符重载
      Base& operator~()
      {
            this->data = ~(this->data);
            return *this;
      }
};

int main()
{
      Base a(10);
      Base b = a++;
      b.display(); // 10 临时值  (先赋值, 再运算)
      a.display(); // 11

      Base c = ++a;
      c.display(); // 12
      a.display(); // 12

      // ~按位取反: 补码的有符号整数，数值上刚好等于 `-x -1`
      ~c;
      c.display(); // -13
}