#include <iostream>
using namespace std;

template <typename T1=int, typename T2=double>
class Test{
private:
    T1 first;
    T2 second;
public:
    Test(T1 a, T2 b): first(a), second(b){}
    Test() = delete;    // 禁止使用无参构造函数
    ~Test() = default;

    void show(){
        cout << first << " " << second << endl;
    }
};

int main()
{
    // Test t1(10, 3.14);
    // t1.show();

    Test<int, double> t1(3.14, 10);
    // 指定数据类型 > 自动推导 > 默认数据类型
    t1.show();
    
}

/*
    模板类: 用来生成一些相似的类，类中的数据类型可以被T来代替
    如果是普通类，类中的属性/行为类型是固定
    模板类把数据类型作为模板的参数，这样就可以根据我们传入的数据类型自动推导实例化成对应的类

    template <typename T>  // T是模板参数，用来代替数据类型
    class A{
        
    };
*/