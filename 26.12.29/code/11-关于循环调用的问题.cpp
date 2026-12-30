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

class Test2{
private:
    unique_ptr<Test> p1;    // p1 = new Test;
public:
    Test2():p1(make_unique<Test>()){}
    auto operator->(){ return p1.get(); }
};

int main(){
    Test2 t2;
    t2->show();
    return 0;
}

/*
    Test2 t2;
    做了什么？ --> p1 接收 Test 堆对象的地址

    t2->show();
    做了什么？ -->  
        t2-> 获取到的 test 堆对象的地址;
        为了能正常触发test->show(); 自动又调用了一次->
*/