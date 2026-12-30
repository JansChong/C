#include <iostream>
using namespace std;

/*
构造函数：
    1. 当我们在定义类的时候，如果没有主动完成构造函数，那么编译器会默认在类内生成一个空的构造函数
    2. 如果我们主动定义了构造函数，那么编译器就不会再生成默认的构造函数
    3. 类内的构造函数可能不止一个
    4. 构造函数也可以类内声明，类外定义
    5. 如果有委托构造函数, 则先执行委托构造函数, 再执行构造函数自身
*/

class Student
{
public:
      // 没有显式的定义构造函数时, 编译器会生成一个默认的空构造函数
      // Student() {}

      // 构造函数可以接收参数, 用来初始化成员变量
      Student(string name, int age, float score)
      {
            cout << "参数顺序: name age score" << endl;
            this->name = name;
            this->age = age;
            this->score = score;
      }

      // 构造函数支持重载: 只要参数类型不同、参数个数不同、参数顺序不同
      Student(string name)
      {
            this->name = name;
      }

      // 构造函数的初始化列表: 用来初始化成员变量
      Student(string name, float score, int age) : name(name), score(score), age(age)
      {
            cout << "参数顺序: name score age" << " " << name << " " << score << " " << age << endl;
      }

      // 委托构造函数: C++11之后引入的新特性, 允许构造函数调用同一个类里的另一个构造函数
      // 注意构造函数被调用时, 如果有委托构造函数, 则先执行委托构造函数, 再执行构造函数自身
      Student() : Student("六六", 3, 100.0)
      {
            cout << "委托构造函数(空构造函数)被调用" << endl;
      }
      Student(float score, int age) : Student("小红", score, age)
      {
            cout << "委托构造函数(带参)被调用" << endl;
      }

      // 成员函数要用类的对象调用
      void show(void)
      {
            // this是一个指针, 指向实例对象
            // this->name 简写为 name
            cout << name << "今年" << age << "岁,考了" << score << "分" << endl;
      }

      // 构造函数类内声明 (构造函数没有返回值, 也没有返回值类型)
      Student(int);

private:
      string name;
      int age;
      float score;
};

// 构造函数支持 **类内声明, 类外定义**
Student::Student(int a)
{
      cout << "带一个参数的构造函数" << endl;
}

int main()
{
      // 创建对象时, 会自动调用构造函数

      // 没有传参时, 调用默认生成的空构造函数
      Student s0; // 输出: 参数顺序: name age score \ 委托构造函数(空构造函数)被调用
      // 传递参数时, 按构造函数的参数列表传递
      Student s1("张三", 18, 100.0); // 输出: 参数顺序: name age score
      // 构造函数支持重载: 只要参数类型不同、参数个数不同、参数顺序不同
      Student s2("李四");
      // 构造函数初始化列表
      Student s3("王五", 98.0, 20); // 输出:  参数顺序: name score age
      // 委托构造函数
      Student s4(99.0, 17); // 输出: 参数顺序: name score age \ 委托构造函数(带参)被调用

      // 成员函数要用类的对象调用
      s1.show(); // 张三今年18岁,考了100分
      s3.show(); // 王五今年20岁,考了98分
      s4.show(); // 小红今年17岁,考了99分
      s0.show(); // 六六今年3岁,考了100分
}