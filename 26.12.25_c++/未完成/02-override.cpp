#include <iostream>
using namespace std;

class shape{
public:
    virtual double getArea()
    {
        return 0.0;
    }
};

class circle:public shape{
private:
    double r;
public:
    circle(double r):r(r){}

    virtual double getArea() override
    {
        return 3.14*r*r;
    }
    /*
        C++ 11版本之后引入的，用于修饰子类重写的虚函数
        作用： 告诉编译器，这个函数是重写父类的虚函数，请编译器帮我检测，有没有成功重写，没有就会直接报错
        注意： override关键字是否是必须的？不是必须的，但是还是建议使用
        核心价值：防止手滑/粗心导致写错函数的名字，造成"以为是是重写，实际是重载"的bug
    */
};

class Square:public shape{
private:
    double a;
public:
    Square(double a):a(a){}

    virtual double getArea() override
    {
        return a*a;
    }
};


int main()
{
    shape *arr[] = {new circle(2),new Square(3)};
    for(int i = 0;i<2;i++)
    {
        cout << arr[i]->getArea() << endl;
    }

    delete arr[0];
    delete arr[1];
    return 0;
}