#include <iostream>
using namespace std;

class Array
{
private:
      int size;

public:
      // 定义 int * 指针
      int *arr;

      // 构造函数初始化列表
      Array(int size) : size(size)
      {
            // 申请 size 类型的空间, 返回指针给 arr
            arr = new int[size];
      }

      // 析构: 释放空间
      ~Array()
      {
            delete[] arr;
      }

      // 中括号重载
      int &operator[](int index)
      {
            // 返回指定下标的数组项的 引用
            return this->arr[index];
      }

      // 等号重载 => 将一个数组拷贝到另一个数组
      void operator=(Array &a)
      {
            for (int i = 0; i < size; i++)
            {
                  this->arr[i] = a.arr[i];
            }
      }
};

int main()
{
      // 调用构造函数初始化, 申请一个 10 int 的空间, 此时 实例对象的公共属性 arr 等于该空间的首地址
      Array a1(10);
      // 这里不是调用中括号重载, 只是实例对象的公共属性 a1.arr[0] 的赋值;
      a1.arr[0] = 1;

      // 实例对象a1 调用 中括号重载, 返回该 数组项的引用
      a1[1] = 2; // a1.operator[](1) = 2; 等价于 this->arr[1] = 2;

      // 实例对象, 申请一个 10 int 的空间, 此时 实例对象的公共属性 arr 等于该空间的首地址
      Array a2(10);
      // 等号重载, 将一个实例对象的数组拷贝到另一个实例对象的数组中
      a2 = a1; // a2.operator=(a1);

      cout << a2[1] << endl; // 2
}