/*
    C++11版本之后才支持的特性
    Lambda（拉姆达）是不用写函数名的临时函数，适合写一小段逻辑，不用单独跑到类外去单独定义函数

    语法：
    [捕获列表](参数列表) -> 返回值类型 {函数体};
    []:不捕获（空）
    [=]:值捕获：把当前作用域内现存能访问到的所有的变量，以值的方式捕获到Lambda函数中（在Lambda函数内不可以修改捕获的变量）
    [&]:引用捕获：把当前作用域内现存能访问到的所有的变量，以引用的方式捕获到Lambda函数中（在Lambda函数内可以修改捕获的变量）
    [a]:值捕获变量a
    [&a]:引用捕获变量a
    [=,&a]:值捕获所有变量，引用捕获变量a
*/
#include <iostream>
using namespace std;

int a = 40;

int main()
{
    /*
    auto add = [](int a, int b) -> int{
        return a + b;
    };
    // auto关键字：自动推导变量类型（不是一种具体的类型）
    // 告诉编译器：你自己根据=右边的值，推导出add的类型
    cout << add(1, 2) << endl;

    int x = 10;
    int y = 20;
    int z = 30;
    auto add = [=]() -> void{
        // x += 1;
        // y += 2;
        // z += 3;
        a += 4;
        cout << "x = " << x << endl;
        cout << "y = " << y << endl;
        cout << "z = " << z << endl;
        cout << "a = " << a << endl;
    };
    add();

    int x = 10;
    int y = 20;
    int z = 30;
    auto add = [&]() -> void{
        x += 1;
        y += 2;
        z += 3;
    };
    add();

    cout << "x = " << x << endl;
    cout << "y = " << y << endl;
    cout << "z = " << z << endl;
    cout << "a = " << a << endl;

    int x = 10;
    int y = 20;
    int z = 30;
    auto add = [x](){   // 当Lambda函数的返回值是void类型，可以省略 ->void
        // x += 1;
        cout << "x = " << x << endl;
        // cout << "y = " << y << endl;
        // cout << "z = " << z << endl;
    };
    add();

    int x = 10;
    int y = 20;
    int z = 30;
    auto add = [=, &x](){   // 当Lambda函数的返回值是void类型，可以省略 ->void
        x += 1;
        cout << "x = " << x << endl;
        cout << "y = " << y << endl;
        cout << "z = " << z << endl;
    };
    add();*/

    int data[] = {10,20,30,40,50};
    int sum = 0;
    auto add = [=, &sum](){   // 当Lambda函数的返回值是void类型，可以省略 ->void
        for(int i=0; i<sizeof(data)/sizeof(int); i++)
            sum += data[i];
        cout << "sum = " << sum << endl;
    };
    add();
    return 0;
}

/*
    练习：
    1. 给定一个数组，通过Lambda函数求出数组中所有元素的和
*/