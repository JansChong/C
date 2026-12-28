#include <iostream>
using namespace std;
/*
// 1. final
// 1.1 应用在类的上面，作用：防止该类被继承
class A final{  // 此时此刻类A是不允许被继承的

};

class B : public A{  // 错误，A类被final修饰了，不能被继承
    
}

// 1.2 应用在类的函数上面
class A{  // 此时此刻类A是不允许被继承的
public:
    virtual void func() final{  // 此时此刻func函数是不允许被重写的
    }
};

class B : public A{  // 此时此刻类A是不允许被继承的
public:
    void func(){  // 错误，func函数被final修饰了，不能被重写,但是可以被重载
        
    }
};

// 2. default(显式默认)
// C++规定： 如果我们没有写构造/析构函数，编译器会自动生成一个默认的构造/析构函数
// 那假如我们显式的定义了构造函数，那么编译器就不会再帮我们生成默认的构造/析构函数了
class A{
private:
    int a;
public:
    A(int a):a(a){ }    // 构造函数
    A() = default;  // 显式默认构造函数
    ~A() = default;  // 显式默认析构函数
};

// 3. delete(删除函数)
class A{
private:
    int a;
public:
    A(int a):a(a){ }    // 构造函数
    A() = default;  // 显式默认构造函数
    A(const A&) = delete;  // 禁止生成拷贝构造函数

    ~A() = default;  // 显式默认析构函数
};*/

class A{
private:
    int a=0;
public:
    A() = default;  // 显式默认构造函数
    ~A() = default;  // 显式默认析构函数
    void cout_test(){
        a++;
    }

    virtual void cout_test_pro() const{ // const关键字如果修饰的是类里的成员函数，那么这个函数将不可以再修改类内的变量
        // a++;
        cout << a << endl;
    }
};

// class B: public A{
// public:
//     void cout_test_pro() const override{ // const关键字也是会被纳入到函数的签名中的
//     }
// };

int main(){
    A a;
    a.cout_test();
    a.cout_test_pro();

    const A a1;
    // a1.cout_test();
    a1.cout_test_pro(); // 常对象只能调用const修饰的成员函数
    return 0;
}

