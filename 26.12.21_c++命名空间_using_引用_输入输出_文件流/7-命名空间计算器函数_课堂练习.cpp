#include <iostream>

using namespace std; // 我要使用命名空间 std 内的所有内容

// 定义命名空间
namespace calc
{
      int sum(int a, int b);
      int sub(int a, int b);
      int mul(int a, int b);
      int div1(int a, int b); // div 在c++ 中是除法运算符 保留字
}
using namespace calc;

int calc::sum(int a, int b)
{
      return a + b;
}

int calc::sub(int a, int b)
{
      return a - b;
}

int calc::mul(int a, int b)
{
      return a * b;
}

int calc::div1(int a, int b)
{
      return a / b;
}

int main()
{
      int a = 10, b = 5;
      cout << sum(a, b) << endl;  // 15
      cout << sub(a, b) << endl;  // 5
      cout << mul(a, b) << endl;  // 50
      cout << div1(a, b) << endl; // 2
      return 0;
}