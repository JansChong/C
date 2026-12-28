#include <iostream>
using namespace std;

class Base
{
private:
      int m;

public:
      Base() = default;
      ~Base() = default;

      // 以下调用逻辑不通, 这种调用方式 会找 带参构造函数
      // Base &operator()(int a)
      // {
      //       this->m = a;
      //       return *this;
      // }
      // Base b(10); // 报错: 没有用于初始化“Base”的匹配构造函数

      // 所以小括号重载可以不带返回值, 只赋值就可以了
      void operator()(int a)
      {
            this->m = a;
            return;
      }

      void show_m()
      {
            cout << this->m << endl;
      }
};

int main()
{
      // Base b(10); // 报错: 没有用于初始化“Base”的匹配构造函数

      Base b;
      b(10);
      b.show_m(); // 10
}