// 友元类： 把整个类设置为友元，那么该类中的所有成员函数都有权访问另一个类的私有和保护成员

#include <iostream>
using namespace std;

class A {
protected:
    int m = 100;
private:
    int n = 99;
public:
    friend class B; // 把类B设置为友元类
    // void showB_x(B& b) {
    //     cout << b.x << endl;
    // }
};

class B {
protected:
    int x = 10;
private:
    int y = 9;
public:
    void showA_m(A& a) {
        cout << a.m << endl;
    }  
    void showA_n(A& a) {
        cout << a.n << endl;
    } 
    
    friend class C; // 把类A设置为友元类
};

class C: public B {
public:
    void showB_x(B& a) {
        cout << a.x << endl;
    }  
    void showB_y(B& a) {
        cout << a.y << endl;
    } 
   
};
// 注意： 
// 1. 友元的关系不具备传递/继承特性，A是B的友元，B是C的友元，C不是A的友元
// 2. 友元的关系是单向的，A是B的友元，B不是A的友元

int main() {
    A a;
    B b;
    b.showA_m(a);
    b.showA_n(a);
}

/*
    友元的优点：
        1. 在某些需要跨类访问私有/保护成员的场景下，友元可以简化代码
        2. 方便运算符的重载（后面才学）
    友元的缺点：
        1. 破坏了类的封装性，降低代码的独立性，私有/保护成员可以被外部访问
        2. 友元关系是单向的，不具备传递/继承特性
    总结：
        过度使用友元会让类的边界混乱，所以尽量少用。
*/