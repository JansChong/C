#include <iostream>
using namespace std;

/*
    为什么需要虚析构？
    当我们使用父类指针取管理子类对象时，在delete父类指针指挥触发父类的析构，并不会触发子类的析构
    由于父类指针不会触发子类析构，就会造成内存泄漏

    虚析构目的： 当delete父类指针时，会触发动态多态，会优先调用子类的析构，再调用父类的析构
*/
class Base {
public:
    Base() {
        cout << "Base 构造" << endl;
    }
    virtual ~Base() {
        cout << "Base 析构" << endl;
    }
};

class Son : public Base {
public:
    int *p;
    Son() {
        p = new int[10];
        cout << "Son 构造" << endl;
    }

    ~Son() {
        delete[] p;
        cout << "Son 析构" << endl;
    }
};

int main()
{
    Base *p = new Son();
    delete p;
    /*
        执行顺序：
        1. delete p;： 因为p的类型是Base *，会主动寻找Base类中的析构。
    */
    return 0;
}

