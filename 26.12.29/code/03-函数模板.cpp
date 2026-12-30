#include <iostream>
using namespace std;

/*
    函数模板:创建通用函数，类型不固定
    由编译器根据传入的实参类型去自动推导，生成对应类型的函数

    语法：
    template<typename T1, typename T2, typename T3...>
    int fun(T1 a, T2 b, T3 c...)
    {
        
    }
    1. template:函数模板的关键字
    2. typename:声明一个模板参数（也可以用class）
    3. T：通用数据类型，代表的是任意类型
*/

template<typename T>
T func(T a, T b)        // 需要注意： 设定的可以推导的类型，是不可以同时代表两层含义的
{
    return a>b?a:b;
}

template<typename T1, typename T2>
T1 test(T1 a, T2 b)
{
    return a>b?a:b;
}

int main()
{
    cout << func(10, 20) << endl;
    cout << func(3.14, 4.456) << endl;
    cout << func("hello", "world") << endl;


    cout << test(10, 20) << endl;

}