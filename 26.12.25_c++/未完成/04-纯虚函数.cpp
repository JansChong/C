#include <iostream>
using namespace std;

class Animal{
public:
    virtual void speak() = 0;   // 纯虚函数，没有函数体，必须在派生类中实现
    
};

class Cat:public Animal{
public:
    virtual void speak(){
        cout << "喵喵喵" << endl;
    }
};

class Dog:public Animal{
public:
    virtual void speak(){
        cout << "汪汪汪" << endl;
    }
};

int main()
{
    // Animal a;
    return 0;
}

/*
    纯虚函数： 没有函数体的函数
    关键字：virtual
    语法： virtual 返回值类型 函数名(参数列表) = 0;

    当类中至少有一个纯虚函数的时候，那么这个类统一都叫做抽象类。
    抽象类的特性：不可以实例化成对象。

    抽象类的作用：
    1. 定义接口规范，规定子类必须拥有哪些函数（强制子类去完成纯虚函数的重写）。
    2. 只用来做父类，配合父类指针/引用实现多态。
*/