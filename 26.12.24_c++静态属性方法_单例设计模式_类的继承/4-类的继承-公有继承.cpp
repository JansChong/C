/*
    类的继承： 让一个新的类去复用另一个旧的类，并且还可以在此基础上拓展自己的功能
    类的继承种类：
        公有继承：public (公共)
        保护继承：protected (类内 及其 子类)
        私有继承：private (类内)

    继承的语法：
    class 子类 : 继承方式 父类名{

    }

    公有继承：
    子类可以访问父类中的public 和 protect区域中的内容(包括属性+方法/行为)，但是不能访问父类中的private区域中的内容

    补充：
    父类中的public  --> 子类中的public
    父类中的protected -- > 子类中的protected
    父类中的private  --> 子类不可见
*/

#include <iostream>
using namespace std;

class A
{
public:
      void hello()
      {
            cout << "hello" << endl;
      }

protected:
      void world()
      {
            cout << "world" << endl;
      }
};

class B : public A
{
public:
      void test()
      {
            world(); // 类内访问 protected
      }

      // public继承 => 相当于把 public 和 protected 拷贝了一份到子类中
      // public:
      //       void hello()
      //       {
      //             cout << "hello" << endl;
      //       }

      // protected:
      //       void world()
      //       {
      //             cout << "world" << endl;
      //       }
};

int main()
{
      B b;
      b.hello(); // "hello"
      b.test();  // "world"
}
