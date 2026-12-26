
#include <iostream>
using namespace std;

/*
    练习： 设计一个学生类
    属性： 姓名、性别、年龄（设置为私有）
    行为： 学习、睡觉、吃饭设置为公有
    创建一个学生的对象，通过这个对象来完成调用成员函数和属性的赋值。
*/


// 定义一个类
class Student
{
public: // 公有
      void set_name(const string &param);
      void set_age(const int &param);
      void set_sex(const int &param);
      void learn();
      void sleep();
      void eat();

      // 在类内声明、类外实现函数·-->默认都是内联函数
      // 般情况下，类的定义和命名空间都是会选择写在头文件中
      // 所以头文件一旦展开，函数是普通函数的话，会容易出现多重定义的错误
      // 所以为了保证语法能通过，类内定义的函数会默认添加inline关键字让成员函数变成内联函数
      // 内联函数会在编译的时候合并，不会出现函数的重复定义

      // 内敛函数本身是向编译器提供了一个建议，那么这个建议如果让编译器能采纳，这个条件:要简单
      // 如果函数过于复杂，编译器会忽略这个建议，直接按照普通函数来处理



protected: // 保护 - 子类、类内 可以使用
private:   // 私有 - 只允许类内访问
      // 成员变量
      string name;
      int age;
      int sex; // 0 - 男 1 - 女
};


void Student::set_name(const string &param)
{
      name = param;
}

void Student::set_age(const int &param)
{
      age = param;
}

void Student::set_sex(const int &param)
{
      sex = param;
}

void Student::learn(string name)
{ // 定义一个名为learn的函数，接收一个字符串类型的参数name
      cout << name << " 正在学习" << endl;
}

void Student::sleep(string name)
{
      cout << name << " 正在睡觉" << endl;
}

void Student::eat(string name)
{
      cout << name << " 正在吃饭" << endl;
}


int main()
{

      Student zhangsan;
      zhangsan.set_name("张三");
      zhangsan.set_age(18);
      zhangsan.set_sex(0);
      zhangsan.learn("张三"); // 张三 正在学习
      zhangsan.eat("张三");   // 张三 正在吃饭
      zhangsan.sleep("张三"); // 张三 正在睡觉

      Student lisa;
      lisa.set_name("丽莎");
      lisa.set_age(18);
      lisa.set_sex(1);
      lisa.learn("丽莎"); // 丽莎 正在学习s
      lisa.eat("丽莎");   // 丽莎 正在吃饭s
      lisa.sleep("丽莎"); // 丽莎 正在睡觉s

      // 和结构体类似, 类也能定义对象的指针
      Student s1;

      Student *s2 = &s1;
      Student *s3 = new Student();
      s3->set_name("李四");
      s3->set_age(18);
      s3->set_sex(0);
      s3->learn("李四"); // 李四 正在学习
      s3->eat("李四");   // 李四 正在吃饭
      s3->sleep("李四"); // 李四 正在睡觉
      delete s3; // new是在堆上面申请空间， 所以记得delete
}