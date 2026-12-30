/**
 *
 * 面向对象: 把所需的资源封装成类, 当有需求时, 可以用类来构建对象, 让多个对象共同完成任务
 *
 * 面向对象的三大特性: 封装, 继承, 多态
 * 1. 封装: 把数据和方法存放在一起, 形成一个类, 对外隐藏内部的实现细节, 仅对外暴露可供调用的接口 来实现功能
 * 2. 继承: 一个类可以从另一个类那里继承现有的数据/方法
 * 3. 多态: 同一个接口/方法, 在不同的对象上可以表现出不同的行为
 *
 *
 * 封装:
 * 语法:
 * class 类名{
 *     3个权限控制符
 *     public  // 公有 - 类内，类外，子类都可以访问
 *     protected // 保护 - 子类、类内 可以使用
 *     private // 私有 - 只允许类内访问
 * }
 *
 * 使用类的流程
 * 1. 定义类: 一般情况下是定义在头文件中,
 */

#include <iostream>
using namespace std;

// 定义一个类
class Student
{
public: // 公有 - 类内，类外，子类都可以访问
      string name;
      int age;
      void set_sex(int a)
      {
            _sex = a; // 类内 通过函数 访问私有成员
      }
      void cout_sex()
      {
            if (_sex == 0)
            {
                  cout << "男" << endl;
            }
            else
            {
                  cout << "女" << endl;
            }
      }

protected: // 保护 - 子类、类内 可以使用
private:   // 私有 - 只允许类内访问
      string _name;
      int _sex;
};

int main()
{
      // 创建对象
      Student zs;
      // zs._name = "张三"; // 错误, _name和_sex是private的, 只能在类(的括号)内访问

      zs.name = "张三"; // 正确, name是public的, 可以在类外访问
      zs.age = 18;

      zs.set_sex(1); // 设置性别
      zs.cout_sex(); // 输出性别

      return 0;
}




#if 0
/*
    面向对象：把所需的资源封装成类，当有需求时，可以用类来构建对象，让多个对象共同帮我完成任务

    面向对象的三大特性：
    1. 封装： 把数据/方法存放在一起，形成一个类
             对外隐藏内补的实现细节，仅通过隔开的接口来实现数据的交互
    2. 继承： 一个类可以从另一个类那里继承现有的数据/方法
    3. 多态： 同一个接口/方法。在不同对象上可以表现出不同的行为。

    封装：
    语法：
    class 类名{
    public:         // 公有： 类内，类外，子类都可以访问

    protected:      // 保护： 子类，类内可以访问  

    private:        // 私有： 只允许类内访问
        
    };

    使用类的流程：
    1. 定义类： 一般情况下是定义在头文件中，如果没有的话也可以定义在.cpp文件中
    2. 创建对象： 类名 对象名;
    3. 通过对象访问内部成员（属性/行为）
*/

#include <iostream>

using namespace std; // 表示： 我要使用命名空间std内的所有内容

class student{
public:         // 公有： 类内，类外，子类都可以访问
    void setname(string name){
        name_ = name;
    }

    void coutname(){
        cout << name_ << endl;
    }
      
protected:      // 保护： 子类，类内可以访问  

private:        // 私有： 只允许类内访问
    string name_;
    int age_; 
};

int main(void)
{
    student zs;
    // zs.name_ = "zhangsan"; // 此时访问不到name_， 因为私有属性只能类内访问
    // zs.age_ = 18; // 同理
    // cout << zs.name << endl;
    // cout << zs.age << endl;

    zs.setname("zhangsan");
    zs.coutname(); // zhangsan
}

/*
    练习： 设计一个学生类
    属性： 姓名、性别、年龄（设置为私有）
    行为： 学习、睡觉、吃饭设置为公有
    创建一个学生的对象，通过这个对象来完成调用成员函数和属性的赋值。
*/

#endif