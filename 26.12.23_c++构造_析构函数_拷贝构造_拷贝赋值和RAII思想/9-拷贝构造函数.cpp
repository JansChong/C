#include <iostream>

extern "C"
{
#include <string.h> // strcpy() 用
}

using namespace std;

/*
    拷贝构造函数： 当初始化的时候，如果面对的是对象，那么就需要用到拷贝构造函数
    当我们没有主动去写拷贝构造函数时，那么编译器会自动生成一个默认的拷贝构造函数
    但是此时的拷贝属于浅拷贝.
    浅拷贝（默认拷贝）： 只会复制指针的地址，不会申请新的内存，所以使用浅拷贝的话，两个对象共用同一块堆内存,  此时退出程序的话会产生对同一块地址析构两次的错误“double free”

    自己写的拷贝构造函数，属于是深拷贝
    如果我们已经写了拷贝构造函数，那么编译器就不会再生成默认拷贝构造
    深拷贝：为新对象的成员指针申请新的堆空间，并把原对象中的数据复制一份给新堆空间

    总结： 如果拷贝构造函数中出现了申请堆空间的操作，那么最好要写清楚深拷贝构造函数，防止出现浅拷贝造成的double free错误。
*/

// 类内属性: size, ptr
// 构造函数接收参数: size, str => 用 参数size 给 ptr申请空间, ptr 存储 str的值
// 析构函数释放 ptr申请的空间
// 拷贝构造函数 接收同类型对象的引用 => 把引用的size和ptr赋值给新对象

class Data
{
private:
  int size;
  char *ptr;

public:
  Data(int size, const char *str) : size(size)
  {
    ptr = new char[size];
    strcpy(ptr, str);
  }

  ~Data()
  {
    delete[] ptr;
  }

  // 拷贝构造函数 (深拷贝)
  Data(const Data &b)
  {
    // 深拷贝: 属性 单独赋值, 单独申请空间
    size = b.size;
    ptr = new char[size];
    strcpy(ptr, b.ptr);
  }

  void show_msg()
  {
    cout << "size " << size << ", ptr " << ptr << endl;
  }
};

int main()
{
  Data a(10, "hello");

  // 拷贝构造函数 (深拷贝)
  Data b(a); // 创建新对象，走拷贝构造,  b 还不存在，正在创建
  b.show_msg();
  // 拷贝构造函数 (深拷贝)
  Data c = a; // 创建新对象，走拷贝构造,  c 还不存在，正在创建
  c.show_msg();

  // --- 

  // 拷贝赋值 此时仍有问题, 也会double free
  Data a1(10, "hello");
  Data b2(5, "test");
  // 拷贝赋值: b2是已经存在的对象，它本来就有一块 `new` 出来的内存。
  b2 = a1; // 现在没有自定义 `operator=`，编译器自动生成默认拷贝赋值:  b2.size = a2.size,  b2.ptr = a2.ptr; (浅拷贝)

  /*
    // 拷贝赋值 (深拷贝)
    Data& operator=(const Data &b)
    {
        if (this == &b) // 先判断自赋值，直接返回
            return *this;

        // 释放自己旧资源
        delete[] ptr;

        // 复制新数据
        size = b.size;
        ptr = new char[size];
        strcpy(ptr, b.ptr);
        return *this;
    }
  */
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
// │ "abc"        → 只读段（字面量）        │
// │ buf[10]      → 栈（函数内数组）        │
// │ new char[10]  → 堆（必须 delete[]）   │
// │ malloc(10)   → 堆（必须 free）        │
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
