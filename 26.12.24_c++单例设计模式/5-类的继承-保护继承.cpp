/*
    保护继承：
    子类可以访问父类中的public 和 protected区域中的内容(包括属性+方法/行为)，但是不能访问父类中的private区域中的内容
    补充：
    父类中的public  --> 子类中的protected
    父类中的protected -- > 子类中的protected
    父类中的private  --> 子类不可见
*/

#include <iostream>
using namespace std;

class A
{
public:
      int b = 20;
      void hello()
      {
            cout << "hello" << endl;
      }

protected:
      void world()
      {
            cout << "world" << endl;
      }

private:
      int a = 10;
      // C++11版本之后，普通的非静态成员变量，可以在类定义的时候赋初值，叫类内初始值
      // 构造函数的赋值优先级要比类内初始值要高
};

class B : protected A
{
public:
      void test()
      {
            hello();  // 类内访问
            world();  // 类内访问
            cout << b << endl; // 类内访问 => 20
            // cout << a << endl;  // 访问不到 a, 它在父类中是私有的
      }

// protected继承 => 相当于把 public 和 protected 拷贝了一份到子类的protected中
// protected:
      // int b=20;
      //     void hello(){
      //         cout << "hello" << endl;
      //     }
      //     void world(){
      //         cout << "world" << endl;
      //     }
};

int main()
{
      B b;
      // b.hello(); 只能类内、子类访问
      // b.world(); 只能类内、子类访问
      b.test(); 
}
