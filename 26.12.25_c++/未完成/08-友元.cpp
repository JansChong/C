/*
    类的封装：
        protected: 允许类内、子类访问
        private: 只允许类内访问

    友元(friend)函数: 不是类的成员，而是类外定义的函数、
    强调： 一般情况，必须是在类内完成友元函数的声明，才能生效

    友元函数分为两种：
    1. 全局函数做友元
    2. 另一个类的成员函数做友元
*/

#include <iostream>
using namespace std;

class Test{
private:
    int x=10;
protected:
    int y=20;
public:
    friend void show_xy(Test &t);
};

void show_xy(Test &t)
{
    cout << t.x << endl;
    cout << t.y << endl;
}

int main()
{
    Test t;
    show_xy(t);
    return 0;
}

/*
    注意事项：
        1. friend 只在类内声明，具体的实现要在类外
        2. 友元函数是不属于类的，没有this指针
        3. 在友元函数内可以访问类的私有成员、保护成员
*/