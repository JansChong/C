#include <iostream>
#include <exception>
// #include
using namespace std;

void func(int count)
{

      if (count < 1)
      {
            throw "小于1的数字没有阶乘"; // throw 之后的代码不再执行, 直接去到catch
      }
      else if (count > 12)
      {
            throw "int只能存入12以内的阶乘"; // throw 之后的代码不再执行, 直接去到catch
      }
      else
      {
            int factorial = 1;

            // 阶乘
            for (int i = 1; i <= count; i++)
            {
                  factorial *= i;
            }
            cout << count << "!为:" << factorial << endl;
      }
}

int main()
{

      try
      {
            int n;
            cout << "输入一个数字, 返回它的阶乘" << endl;
            cin >> n;
            func(n)
      }
      catch (const char *errMsg)
      {
            cout << errMsg << endl;
      }
      catch (...)
      {
            cout << "未知异常" << endl;
      }
}

// - \(12! = 479\,001\,600 < 2147483647\) ✔ 可以存进 int
// - \(13! = 6\,227\,020\,800 > 2147483647\) ❌ 超过 int 上限，溢出


/*
      goto 标签名

      标签名:
            代码
 */