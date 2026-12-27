#include <iostream>
using namespace std;

/*
      explicit 关键字
      1. 可读性更强: 一眼看出是在哪里构造对象, 不会有隐式转换
      2. 可以避免意外行为: 杜绝编译器自动类型转换带来的逻辑错误
      3. 编译器可以提前报错: 错误出现可以在写代码的时候就暴露, 不用等到运行的时候才发现
*/

#if 0
// 案例 1
class Student
{
public:
      // explicit关键字 加在构造函数之前, 不会有隐式转换
      Student(int age) // explicit Student(int age)
      {
            // 构造函数 输出年龄:
            cout << "Student age = " << age << endl;
      }
};

// 定义一个输出函数, 接收 Student实例对象 参数
void cout_student(const Student &s)
{
      cout << "收到学生对象" << endl;
}

int main()
{
      cout_student(18);
      // `18` 是 `int`，编译器隐式调用 `Student(int age)`，生成一个**临时无名 Student 对象**
      // `const Student &s` 绑定这个临时对象（C++ 允许 const左值引用绑定临时对象）
      // 先执行构造函数输出：Student age = 18
      // 再进入 cout_student 函数，输出：收到学生对象
      return 0;

      // 如果在构造函数之前加上explicit关键字, 则不会触发隐式转换
      // 可以避免意外行为： 杜绝编译器自动类型转换带来的逻辑错误。
}

#endif


class test
{
public:
      // 构造函数: 初始化列表
      explicit test(int a) : a(a) {}

      void show_a() const
      {
            cout << a << endl;
            return;
      }

private:
      int a;
};

int main()
{
      test t1(100); // **直接调用 `test(int)` 构造函数，在 t1 这块内存上直接构造对象，不存在额外临时对象、再拷贝赋值**。

      // 区分三个写法：
      //       1. `test t1(100); ` 直接构造（括号初始化）
      //       2. `test t2{100}; ` 列表初始化
      //       3. `test t3 = 100;` 本来想test(100)隐式转换 + 拷贝，这里因为 `explicit` 直接编译报错


      // test t2 = 100;
      // 不加explicit， test t2 = 100;合法，编译器会自动进行隐式转换，把100转换为test类型
      // 加了explicit， test t2 = 100;不合法，编译器不会自动进行隐式转换，编译器会报错
      // 此时要想进行构建对象只能通过： test t1(100);

      
      // struct stu st1 = {};
      // struct stu st2 = st1;
}