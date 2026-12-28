#include <iostream>
using namespace std;

class A;    // 声明

class B{
public:
    void show_func(A &a);
};

class A{
private:
    int data = 100;
public:
    friend void B::show_func(A &a);
};

void B::show_func(A &a)
{
    cout << a.data << endl;
}

int main()
{
    A a1;
    B b1;
    b1.show_func(a1);
    return 0;
}

/*
    注意事项：
        1. 类的成员函数做友元，除了在前面加friend关键字外，还需要在标明这个函数出自于哪个类
        2. 类的成员函数做友元，这个函数还是要遵循类内声明，类外定义的基本逻辑
*/