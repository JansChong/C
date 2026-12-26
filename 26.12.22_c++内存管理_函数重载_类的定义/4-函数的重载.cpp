#include <iostream>
using namespace std;

void func(void) // c++建立索引 _z4funcv
{
      cout << "func(void)" << endl;
}

void func(int a, float b) // c++建立索引 _z4funcif
{
      cout << "func(int)" << endl;
}


int main()
{

      // 函数重载: 让同一个函数的名字, 可以具备不用的功能/作用
      // 在编译的时候, g++编译器会给每一个函数建立一个索引 (所以函数名相同,但是索引不同)
      
      // 函数重载的条件: 
      // 1. 函数名相同
      // 2. 函数参数不同 (参数个数不同, 参数类型不同, 参数顺序不同)
      
      // 不作为重载的条件: 
      // 1. 返回值不同: 重定义， 因为有一个函数调用不接收你的返回值 f()，无法通过返回值区分要调用哪个函数 （而且c++也不把函数的返回值 作为函数签名）
      // 2. 函数名不同： 不是同一个函数
      // 3. 参数名不同： 重定义
      // 4. 顶层const不同: 为什么？
      // void f(int) 和 void f(const int) 属于顶层 const，不能构成重载，是同一个函数签名，会报重定义。 简单来说，这两种传参的方式都不可以修改实参，算重定义
      // 能用来重载的是底层const： void f(int*) 和 void f(const int*)。 简单来说：int *可以通过指针修改实参的值，而常量指针（指向常量的指针）不可以通过指针修改实参的值； 所以是合法的重载
      
      // 5. 左值引用 和 const左值引用: 类型不同,原本是算的,但是调用时有问题： 传参匹配时容易出现二义性，导致编译报错。 比如：
       // void f(int &a);
       // void f(const int &a);
       // void f(int &&a);

       // int x = 10;
       // f(x); // 优先匹配 int&， 但实际上匹配const int &a 也是可以的
       // f(20); // 匹配 const int& 和 int &&a都可以 
       // 二义性


      func(); // 调用func(void)
}



// 不作为重载的条件: 
// 1. 返回值不同
int func(int a, float b)  // 重复定义
{
}

// 2. 函数名不同
void func1(int a, float b)  // 不是同一个函数
{
}

// 3. 参数名不同
void func(int a, float b) //  重复定义
{
}

// 4. const修饰符不同
void func(const int a, float b) // 重复定义
{
}



// 情况	                   结果	
// f(int) / f(const int)	同一个函数，顶层 const 被忽略，重复定义	
// f(int*) / f(const int*)	合法重载，底层 const 改变类型	
// f(int&) / f(const int&)	合法重载，但可能二义	
// f(int) / f(double)	      合法重载	
// int f() / double f()	      同一个签名，不是重载，重定义	
