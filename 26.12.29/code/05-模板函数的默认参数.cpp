#include <iostream>
using namespace std;

/*
// 定义函数时也是可以给形参默认值的
// 给函数形参默认值时，必须严格按照从右往左的顺序，挨着赋值
// 如果给了默认值，但是函数调用时也给了实参,那么默认值就会被覆盖
void func(int a, int b, int c=30)
{
    cout << "func(int a):" << a << endl;
    cout << "func(int b):" << b << endl;
    cout << "func(int c):" << c << endl;
}*/

template<typename T1 = int>
void fun(T1 a, T1 b)
{
    cout << "a =" << a << endl;
    cout << "b =" << b << endl;
}
// 优先级： 如果能够推导出参数的数据类型，那么优先使用推导出来的数据类型

template<typename T1 = int> // 由于函数没有参数，所以没办法通过函数的参数类型去推导T1的数据类型
void fun2()
{
    T1 a;
    cin >> a;
    cout << "a = " << a << endl;
}

template<typename T1 = int, typename T2=int> // 由于函数没有参数，所以没办法通过函数的参数类型去推导T1的数据类型
void fun3()
{
    T1 a;
    cin >> a;
    cout << "a = " << a << endl;

    T2 b;
    cin >> b;
    cout << "b = " << b << endl;
}

int main()
{
    fun(3.14, 5.67);

    // 当无法自动推导时。解决办法有两个
    // 1. 采用默认数据类型
    // fun2();
    // 2. 显示指定数据类型
    // fun2<double>();

    // 当有多个需要指定类型时，用逗号隔开
    fun3<double, int>();
}