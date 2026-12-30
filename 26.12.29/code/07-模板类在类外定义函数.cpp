#include <iostream>
using namespace std;

template <typename T1, typename T2>
class Test{
private:
    T1 first;
    T2 second;
public:
    Test(T1 a, T2 b): first(a), second(b){}
    Test() = delete;    // 禁止使用无参构造函数
    ~Test() = default;

    void show();            // 声明不需要额外添加
    void set(T1 a, T2 b);   // 正常该怎么写就怎么写                   
};

template <typename T1, typename T2>
void Test<T1, T2>::show()
{
    cout << sizeof(T1) << endl;
    cout << sizeof(T2) << endl;
}

template <typename T1, typename T2>
void Test<T1, T2>::set(T1 a, T2 b)
{
    this->first = a;
    this->second = b;
}

// 1. 类内声明，类外顶的函数，如果要使用T，那么需要在函数前加上template <typename T1, typename T2>
// 2. 在定义函数的时候，还需要在函数名前强制指定<T1, T2>

int main()
{
    Test<int, double> t1(10, 3.14);
    t1.show();
}

/*
    练习：
    定义一个模板类
    功能： 实现寻找最大值
    要求： 
        1. 私有成员，T类型的变量a, b
        2. 实现有参构造
        3. 写一个类内声明，类外定义的成员函数：get_max
*/