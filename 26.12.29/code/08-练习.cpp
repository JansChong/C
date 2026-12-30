/*
    练习：
    定义一个模板类
    功能： 实现寻找最大值
    要求： 
        1. 私有成员，T类型的变量a, b
        2. 实现有参构造
        3. 写一个类内声明，类外定义的成员函数：get_max
*/
#include <iostream>
using namespace std;

template <typename T>
class Test{
private:
    T a, b;
public:
    Test(T a, T b): a(a), b(b){}
    ~Test(){}

    T get_max();
};

template <typename T>
T Test<T>::get_max()
{
    return a > b ? a : b;
}

int main()
{
    Test<int> t1(10, 20);
    cout << t1.get_max() << endl;

    Test<double> t2(10.5, 20.5);
    cout << t2.get_max() << endl;

    return 0;
}