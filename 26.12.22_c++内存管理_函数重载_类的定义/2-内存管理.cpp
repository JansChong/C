#include <iostream>
extern "C"
{
      #include <stdlib.h>
}

using namespace std;

int main()
{

      // C语言:
      // malloc 申请空间
      // calloc 申请空间并且清0
      // realloc 调整空间大小
      // free 释放内存

      // int *p = (int *)malloc(sizeof(int) * 10); // 申请10个int大小的空间
      // p[0] = 10; *(A+N) = A[N]  // 访问成员的方式
      // *(p+0) = 10; // 等价于上面 

      // C++: 申请: new.  释放: delete.
      // int *p = new int; // 申请一个int大小的空间
      // int *q = new int[10]; // 申请10个int大小的空间
      // delete p; // 释放一个int大小的空间
      // delete[] q; // 释放10个int大小的空间, []内不需要加数字,  (我是从后面回来的,注意 delete[] q; 这种写法只能删除数组成员类型相同的情况(比如int数组),  如果是 类的实例对象数组 `Base *a[3] = {new cat(), new dog(), new fish()};`, 数组中的成员不一定类型一样(虽然他们有共同的父类) 这时候 delete[] a 的写法就不能释放内存了  -- `a` 本身是栈上数组，不是 `new[]` 分配出来的，`delete[] a` 直接 UB, 另外三个new出来的对象没有delete掉 内存泄漏, 所以需要单独delete a[0], delete a[1] ...)

      // int *p = new int(10); // 申请一个int大小的空间, 并且初始化为10
      // cout << p << endl; // 输出的是p的地址
      // cout << *p << endl; // 输出的是p指向的值. 

      // int *q = new int[10]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}; // 申请10个int大小的空间, 并且初始化为1-10
      // for(int i = 0; i < 10; i++)
      // {
      //       cout << q[i] << endl; // 遍历输出
      // }

      // int *p = new int(10);
      // int &q = *p; // 引用
      // q = 20; // 修改q的值, 实际上修改的是p指向的值
      // cout << *p << endl; // 20

      // int *p = new int[10]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
      // int (&q)[10] = *reinterpret_cast<int (*)[10]>(p); // 不建议这么使用
      // // p本身就是一个指针, 所以不建议这么去做
      // cout << q[0] << endl; // 1

      return 0;
}

/*
    C语言：
        申请：malloc/calloc/realloc
        释放：free
    C++：
        申请：new
        释放：delete
*/