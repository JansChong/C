#include <iostream>
using namespace std;

template <typename T>
T func(T a)
{
    cout << "template func" << endl;
    return a;
}

int func(int a)
{
    cout << "int func(int a)" << endl;
    return a;
}

int main()
{
    func(10);   // 语法没有问题，但是最终调用的是普通函数

    func(3.14);
    // 普通函数优先于模板函数调用
}