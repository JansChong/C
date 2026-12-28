#include <iostream>
#include <functional>
using namespace std;

class test{
public:
    int func(int a, int b)  
    {
        auto show = [=]()->int{
            return a + b;
        };
          
        return show();
    }

    // 可不可以在这里定义一个类似于通用模板的东西，来保存更多的Lambda函数
    std::function<int(int ,int)> op;
};

int main()
{
    // Lamdba函数只有在不捕获时才可以定义函数指针来使用
    // int (*p)(int , int) = [](int a, int b)->int{
    //     return a + b;
    // };
    // cout << p(1, 2) << endl;

    // int a = 10;
    // int b = 20;
    // [](int c, int d){
    //     cout << c << endl;
    //     cout << d << endl;
    // }(a, b);    // 执行完就结束了，属于用完就丢的情况。

    test t;
    // cout <<  t.func(1, 2) << endl;
    // auto m = t.func(10, 20);
    // cout << m << endl;

    t.op = [=](int a, int b)->int{
        return a + b;
    };
    cout << t.op(10, 20) << endl;

    t.op = [=](int a, int b)->int{
        return a * b;
    };
    cout << t.op(10, 20) << endl;

}

/*
    auto自动推导类型，它可以推导哪些类型，哪些类型不可以被自动推导。
*/