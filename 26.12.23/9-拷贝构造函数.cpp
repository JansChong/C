#include <iostream>

using namespace std;


/** 
  拷贝构造函数: 当初始化的时候, 如果面对的是对象, 那么就需要用到拷贝构造函数
  当没有主动写拷贝构造函数时, 编译器会自动生成一个默认的拷贝构造函数, 此时的拷贝属于 **浅拷贝** !


 */


int main(){

}

// 在 c++ 中,  char *, string 和 new char[10] 区别 

// char *p1 = "hello";            // 指向字符串字面量（只读段）
// char buf[10] = {0};
// char *p2 = buf;                // 指向栈上数组（函数返回就失效）
// char *p3 = new char[10];       // 指向堆数组（必须手动 delete[]）
// char *p4 = (char *)malloc(10);  // 指向堆内存（C 风格，必须 free）

// char *p;  ← 指针本身（栈上，8 字节，存一个地址）
// 它存的地址可以指向：
// ┌─────────────────────────────────────┐
// │ "abc"        → 只读段（字面量）       │
// │ buf[10]      → 栈（函数内数组）       │
// │ new char[10]  → 堆（必须 delete[]）  │
// │ malloc(10)   → 堆（必须 free）      │
// └─────────────────────────────────────┘


// `new char[10]` = 在堆上申请 10 个 char 的空间 ，返回这块空间的首地址
// 正确的关系是：`char *` 是用来"装"`new char[10]` 返回地址的容器。

// string. 和 char * 才是 C++ 里真正要比较的一对：一个是 裸指针 ，一个是 类 。核心区别就一句话： `char *` 只是地址，`string` 是自带内存管理的完整对象 。
// char *s1 = "hello";          // s1 只是个指针（8 字节），指向别人管的只读内存
// string s2 = "hello";         // s2 是个对象，内部自己 new 了内存、自动管理、有长度信息


// （传给 C 函数时）string → char*
// string s = "hello";
// fopen(s.c_str(), "r");     // .c_str() 返回 const char*，只读
// printf("%s\n", s.c_str());

// （赋给 string）char* → string
// const char *p = "hello";
// string s = p;              // 直接赋值，string 内部自己拷贝一份