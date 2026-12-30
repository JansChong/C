/*
    C++中的异常是怎么处理的？
    C++中的自带的异常库：   stdexcept
    头文件：  #include <exception>

    语法：
    try{
        // 可能会发生异常的代码
        throw 异常对象; // 手动抛出异常
    }
    catch(异常类型1){    // 捕获异常

    }
    catch(异常类型2){    // 捕获异常

    }
    catch(...){    // 捕获所有异常

    }
*/

#include <iostream>
#include <exception> // 异常库 头文件
using namespace std;

int main(int argc, char const *argv[])
{
      // int a = 10 / 0;
      // cout << a << endl;

      try
      {
            int a = 10, b;
            cin >> b;
            if (b == 0)
            {
                  throw "除数不能为0";
            }
            else
            {
                  cout << a / b << endl;
            }
      }
      catch (const char *e)
      {
            cout << e << endl;
      }
      catch (...)
      {
            cout << "未知异常" << endl;
      }
      return 0;
}

/*
    计算阶乘：
    n! = 1 * 2 * 3 * ... * n
    规则：
    1. 阶乘不能小于0
    2. 阶乘不能过大
    3. 如果正常计算，打印结果
*/
