// 运算符: + - * / %  <<  >>  ++  --   ..... 这些运算符只能对基本的数据类型进行操作，无法对用户自定义数据类型操作 （例如:结构体 ，类 ，数组 ... ）

#include <iostream>
using namespace std;

// 自定义一个数据类型
struct data
{
    int value;
};

int main()
{
    struct data a;
    a.value = 100;

    struct data b;
    b.value = 200;

    struct data sum = a + b; //+ 运算符无法对用于自定义的数据类型操作!  这时候就要定义一个 函数让它可以操作!
                             // 这里重新定义的 函数 就是一个运算符重载函数!

    int num = 100;
    int num2 = 200;

    int sum3 = num + num2; // 只能对基础的数据类型操作
}