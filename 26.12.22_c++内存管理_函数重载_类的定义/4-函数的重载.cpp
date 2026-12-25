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



// 不作为重载的条件: 
// 1. 返回值不同
int func(int a, float b) // c++建立索引 _z4funcif
{
}

// 2. 函数名不同
void func1(int a, float b) // c++建立索引 _z4func1if
{
}

// 3. 参数名不同
void func(int a, float b) // c++建立索引 _z4funcif
{
}

// 4. const修饰符不同
void func(const int a, float b) // c++建立索引 _z4funcif
{
}



int main()
{

      // 函数重载: 让同一个函数的名字, 可以具备不用的功能/作用
      // 在编译的时候, g++编译器会给每一个函数建立一个索引 (所以函数名相同,但是索引不同)
      
      
      // 函数重载的条件: 
      // 1. 函数名相同
      // 2. 函数参数不同 (参数个数不同, 参数类型不同, 参数顺序不同)
      
      
      // 不作为重载的条件: 
      // 1. 返回值不同 
      // 2. 函数名不同
      // 3. 参数名不同
      // 4. 顶层const不同 
      // 5. 左值引用: 类型不同,原本是算的,但是调用时有问题
      // 6. const左值引用: 

      func(); // 调用func(void)

}