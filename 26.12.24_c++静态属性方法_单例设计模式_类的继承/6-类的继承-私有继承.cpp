/*
    私有继承：
    子类可以访问父类中的public 和 protected区域中的内容(包括属性+方法/行为)，但是不能访问父类中的private区域中的内容
    补充：
    父类中的public  --> 子类中的private
    父类中的protected -- > 子类中的private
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
      // C++11版本之后，普通的非静态成员，可以在类定义的时候赋初值，叫类内初始值
      // 构造函数的赋值优先级要比类内初始值要高
};

class B : private A
{
// private继承 => 相当于把 public 和 protected 拷贝了一份到子类的private中, 此时属性和方法只能类内访问
// private: 只能类内访问
//       int b = 20;
//       void hello()
//       {
//             cout << "hello" << endl;
//       }
//       void world()
//       {
//             cout << "world" << endl;
//       }
//       int a = 10;
};

// 子类也不能访问父类中 private的部分
class C : public B
{
};

int main()
{
      //    C c;
      //    c.hello();
}
