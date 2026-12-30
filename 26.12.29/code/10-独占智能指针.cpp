#include <iostream>
#include <memory>
using namespace std;

class Test{
private:
    
public:
    int *p;
    Test(){ cout << "Test构造" << endl; p = new int[10];}
    ~Test(){ cout << "Test析构" << endl; delete[] p;}
    void show(){ cout << "Test::show()" << endl; }
};

int main()
{
    unique_ptr<Test> ptr(new Test);
    // 定义了一个名字为ptr的独占式智能指针
    // unique_ptr<Test>：模板类，指定模板类中的T类型为Test
    // new Test：用户自己选择申请的堆内存的大小，把地址给了ptr中的T类型指针

    ptr->show();    
    /*
        普通的运算符： + - * /一般情况下只需要调用一次就结束了。
        operator->：编译器会循环执行operator->函数，直到拿到原生堆空间的地址
        简单来说： 虽然我们只写了一个->,但是会触发链式调用，在底层会自动继续追加->，直到拿到原生堆空间的地址

        为什么要这么去设计？
        目标： 让包装的指针的类（智能指针/迭代器），在使用语法上面，跟普通指针一样的用法
    */

    ptr->p[9] = 9;

    // unique_ptr<Test> ptr2 = ptr;
    unique_ptr<Test> ptr2 = move(ptr);
    // move：把ptr中的T类型指针，转移给ptr2中的T类型指针，转移之后，ptr中的T类型指针为空
    ptr2->show();
    return 0;
}

/*
    独占智能指针： unique_ptr
    头文件： #include <memory>
    一块堆内存，同一时间，只能被唯一一个智能指针管理，所有权唯一，不允许出现第二个

    核心规则：
        1. 不能出现拷贝：不能把一个独占智能指针赋值给另一个独占智能指针
        2. 所有权唯一： 一块堆内存只能被唯一一个智能指针管理
        3. 智能指针被销毁时，它会自动释放它管理的堆内存
*/