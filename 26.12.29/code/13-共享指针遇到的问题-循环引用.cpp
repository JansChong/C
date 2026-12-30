/*
思考： 如果有两个房子A和B,各自都有对方的钥匙
A房子存在B房子的钥匙
B房子存在A房子的钥匙
会触发什么结果？
两个房子的计数器永远无法归0，无法触发析构
*/

#include <iostream>
#include <memory>
using namespace std;

class B;

class A{
public:
    // shared_ptr<B> b;
    weak_ptr<B> b;  // 弱指针： 提供访客的通行证，但是不会触发计数器+1
    // 特点： weak_ptr不能直接使用对象，也就是说不能直接用 -> 操作符
    ~A(){
        cout << "A析构" << endl;
    }
};

class B{
public:
    // shared_ptr<A> a;
    weak_ptr<A> a;
    ~B(){
        cout << "B析构" << endl;
    }

    void show()
    {
        cout << "B的show函数" << endl;
    }
};

int main(){
    shared_ptr<A> ptra(new A);
    shared_ptr<B> ptrb = make_shared<B>();
    cout << "ptra的计数器个数： " << ptra.use_count() << endl;
    cout << "ptrb的计数器个数： " << ptrb.use_count() << endl;

    ptra->b = ptrb;
    ptrb->a = ptra;
    cout << "ptra的计数器个数： " << ptra.use_count() << endl;
    cout << "ptrb的计数器个数： " << ptrb.use_count() << endl;

    ptrb->show();
    // ptra->b->show(); 错误，因为b是弱指针，不能直接使用对象
    ptra->b.lock()->show(); // 用法：如果真的非要用弱指针去访问对方，需要提前lock一下，lock会返回一个shared_ptr
    return 0;
}