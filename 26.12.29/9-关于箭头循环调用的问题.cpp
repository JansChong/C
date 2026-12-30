#include <iostream>
#include <memory>
using namespace std;

class Base
{
public:
      Base() { cout << "Base构造" << endl; }
      ~Base() { cout << "Base析构" << endl; }
      void show() { cout << "Base::show()" << endl; }
};

class Base2
{
private:
      unique_ptr<Base> p1;

public:
      Base2() : p1(make_unique<Base>()) {} // make_unique，自动 new, 相当于new Base
      // 不就是 unique_ptr<Base> p1 = make_unique<Base>();  嘛

      auto operator->() { return p1.get(); } // 拿到 new Base 的裸指针, 类型是 (Base *)
      // 这小子 用 unique_ptr 包一层、再用 operator-> 假装自己是指针
      //  `operator->` 有个特殊规则：它会被编译器反复调用，直到拿到一个 真正的裸指针 才停
};

int main()
{
      Base2 t2;   // 本来t2里面只有一个属性p1 是一个独占指针
      t2->show(); // 通过->重载, 返回p1指针的堆地址
      // 第 1 步：调 t2.operator->()  → 拿到 Base* 裸指针
      // 第 2 步：编译器发现拿到的已经是裸指针了，就不再调 operator->，
      //    直接对这根裸指针做成员访问，等价于 (裸指针)->show()
      
      // 所以`operator->()` 只被调了 1 次 ，不是 2 次。之所以要“反复调用”，是为了应对 套娃 的情况 —— 比如`operator->` 返回的还是一个带`operator->` 的对象，编译器就继续往下钻，一直钻到裸指针为止。你现在只包了一层，所以调一次就到底了。

      return 0;
}

/*
    Base2 t2;
    做了什么？ --> p1 接收 Base 堆对象的地址

    t2->show();
    做了什么？ -->
        t2-> 获取到的 base 堆对象的地址;
        为了能正常触发base->show(); 自动又调用了一次->
*/