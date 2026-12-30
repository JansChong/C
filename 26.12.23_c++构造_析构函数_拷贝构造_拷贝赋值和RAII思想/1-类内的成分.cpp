#include <iostream>
using namespace std;
/*
类内的成分：
    class 类名{
    public:
        // 构造函数： 负责对象的初始化。比如文件流，内存分配
        // 强调：
            1. 构造函数没有返回值、也没有返回值类型
            2. 构造函数的名字必须和类名一样
            类名(参数列表){函数主体}

        // 析构函数：负责释放对象占用的资源。比如文件关闭，内存释放
        // 强调：
            1. 析构函数没有返回值、也没有返回值类型
            2. 析构函数的名字：在类名的前面加 ‘~’
        ~类名(参数列表){函数主体}

    protected:

    private:
    };
*/

void func(int i)
{
     cout << "普通的全局函数func" << endl;
}

class A
{
public:
     void func(void)
     {
          cout << "类A的void func" << endl;
     }
     void func(int i)
     {
          cout << "类A的int func" << endl;
     }
};

int main()
{
     // 回顾函数指针:
     // void (*p)(int) = func;  // 虽然这里只写了一个函数的名字, 但实际赋值的时候, 会自动取地址
     // void (*p)(int) = &func; // 二者等价

     // 类内函数指针:
     void (A::*p)(int) = &A::func; // 如果写的函数指针是指向类内的成员函数,那么必须要 **显式的取地址**
     // &A::func  =>  获取类内所有相同名字的函数集合
     // void (A::*p)(int) = 被赋值, 从集合中找合适的函数, 并取地址赋值给p

     A a;
     (a.*p)(10); // "类A的int func"

     // 关于函数指针的大小
     int *q;
     cout << sizeof(q) << endl; // 8字节
     cout << sizeof(p) << endl; // 16字节 因为类内函数的函数指针要 **额外存储** 一个this

     return 0;
}