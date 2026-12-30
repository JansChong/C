/*
    共享智能指针：
    简单来说：把堆空间比作是一个房子，一个房子可以有多个钥匙
    如果房子只有一把钥匙 --> 独占式智能指针
    如果房子有多把钥匙   --> 共享式智能指针

    共享智能指针是怎么确定这栋房子有多少把钥匙的？
    内置了一个计数器，记录有多少把钥匙

    操作逻辑：
    1. 每多一把钥匙，计数器就+1
    2. 每回收一把钥匙，计数器就-1
    3. 当计数器为0时，就代表这栋房子没有人住了，会自动触发回收堆空间的操作
    结论： 如果计数器不归0，那么堆空间就不会被回收

    头文件：#include <memory>
    定义：std::shared_ptr<类型> 变量名(new 类型);
*/

#include <iostream>
#include <memory>
using namespace std;

class Test{
private:
public:
    Test(){ cout << "Test构造" << endl; }
    ~Test(){ cout << "Test析构" << endl; }
    void show(){ cout << "Test::show()" << endl; }
};

int main()
{
    shared_ptr<Test> ptr(new Test);
    ptr->show();
    cout << "ptr的引用计数：" << ptr.use_count() << endl;

    shared_ptr<Test> ptr2 = ptr;
    cout << "ptr的引用计数：" << ptr.use_count() << endl;

    ptr2.reset();   // 回收ptr2的钥匙
    cout << "ptr的引用计数：" << ptr.use_count() << endl;
    
    ptr.reset();   // 回收ptr的钥匙
    while(1);
    return 0;
}

