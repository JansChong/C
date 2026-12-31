#include <iostream>
using namespace std;

class Data
{
public:
    // C++17 之前（标准）
    // 普通静态成员变量：类内声明，类外定义初始化。
    static int a; // 类内的静态变量，但是这里只是变量的声明，不是变量的定义

    int b;

    // 静态成员函数本身不会携带this指针,所以只能访问静态成员变量
    // 静态成员函数特性： 不需要函数的对象就可以完成调用
    static void cout_a()
    {
        cout << a << endl;
        // cout << b << endl;
    }
};

// 想要使用这个变量a:
// C++17 之前（标准）: 普通静态成员变量：类内声明，类外定义初始化。
// 1. 在类内声明，在类外定义
int Data::a = 0; // 在类外初始化，不赋初值默认值是0
// 类内的静态成员变量，不存在于对象的内存空间中。
// 作用1： 所有的对象共用同一个静态成员变量
// 作用2： 专门给类内静态成员函数访问内存用的

int main()
{
    Data d;
    // d.set_a(10);
    d.a = 10; // 实例对象共享一个静态属性
    d.cout_a();

    Data d2;
    // cout << d2.a << endl;
    d2.cout_a();

    Data d3;
    // cout << d3.a << endl;
    d3.cout_a();

    // 可以直接通过类而无须通过实例对象来调用方法
    Data::cout_a(); // 这里可以越过对象的限制来完成函数的调用
    return 0;
}

// 类似于 javascript的 静态属性 和 静态方法
// 实例对象共享一个静态属性
// 可以直接通过类而无须通过实例对象来调用方法


// C++17 及以后
// 支持 inline static，可以直接在类里面定义静态成员变量
// inline static int x = 100; // 声明+定义，不用写在外面