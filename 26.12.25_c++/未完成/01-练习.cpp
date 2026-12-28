/*
    练习： 定义父类shape
    包含虚函数： getArea() 获取面积
    派生出: Circle(圆)、Square(正方形)...
    要求：
        1. 使用多态，父类指针调用getArea自动获取对应图形的面积
*/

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

    virtual double getArea()
    {
        return 3.14*r*r;
    }
};

class Square:public shape{
private:
    double a;
public:
    Square(double a):a(a){}

    virtual double getArea()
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