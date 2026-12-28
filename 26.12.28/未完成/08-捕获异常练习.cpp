#include <iostream>
#include <exception>
using namespace std;
/*
    计算阶乘：
    n! = 1 * 2 * 3 * ... * n
    规则：
    1. 阶乘不能小于0
    2. 阶乘不能过大
    3. 如果正常计算，打印结果
*/

int jiecheng(int n)
{
    if(n<0)
    {
        throw "阶乘不能小于0";
        cout << "测试1" << endl;
    }
    else if(n>12)
    {
        throw "阶乘不能过大";
        cout << "测试2" << endl;
    }
    else
    {
        int res = 1;
        for(int i = 1; i <= n; i++)
        {
            res *= i;
        }
        return res;
    }

    cout << "测试3" << endl;
}

// 如果代码触发了throw，那么程序就会跳出当前的代码块，直接跳到catch{}部分
// 结论： throw后的代码将不会再运行

int main(int argc, char const *argv[])
{
    try{
        int n;
        cin >> n;
        cout << jiecheng(n) << endl;
    }   // try{}部分的代码：也叫做异常捕获区域
    catch(const char* msg)
    {
        cout << msg << endl;
    }
    catch (...)
    {
        cout << "未知异常" << endl;
    }
    return 0;
}


