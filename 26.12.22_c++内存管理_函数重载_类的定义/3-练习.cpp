#include <iostream>
using namespace std;
int main()
{

      // 使用new申请10个int并且完成初始化
      // 使用左值引用访问其中的第三个, 赋值为100
      // 循环打印
      // 释放内存

      int *p = new int[10]{1,2,3,4,5,6,7,8,9,10};

      int (&q)[10] = *reinterpret_cast<int (*)[10]>(p);
      q[2] = 100;

      for (int i = 0; i < 10; i++){
            cout << q[i] << endl;
      }
      delete[] p;
      
}