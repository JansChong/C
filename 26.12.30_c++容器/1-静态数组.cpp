/**
 * 容器: 简单说就是存放数据的集合/盒子
 * STL容器: 标准模板库容器: 是C++自带的一套线程的工具库
 * STL容器分为: 顺序容器、关联容器、无序关联容器
 * STL容器的种类: array/vector/set/list/map
 *
 * 迭代器: 迭代器是STL容器的一个指针, 用来访问容器中的元素
 * begin(): 返回容器中第一个元素的迭代器 (指针?)
 * end(): 返回容器中最后一个元素之后的迭代器 (指针?)
 * 即左闭右开 => [begin, end) : 返回容器中所有元素的迭代器范围
 *
 * 常用函数:
 * size() --> 返回容器中元素的个数
 *
 * ---
 * array静态数组: C++11中新增的容器, 它是一个固定大小的数组, 元素是连续存储的, 元素个数在创建时就已经确定且不能改变
 * 注意: 静态跟static没有关系, 这里的静态只是指不可变的意思
 *
 * 与之前学过的数组的区别:
 * 底层逻辑类似, 但数组没有迭代器, 而array是有迭代器的, 所以array可以像指针一样使用
 *
 * 缺点:
 * 1. array的大小在创建时就已经确定, 无法改变
 * 2. 不能使用动态分配,内存空间在编译时就必须确定下来, 不可以在运行时决定
 *
 * 头文件: #include <array>
 */

#include <iostream>
#include <array>

int main()
{
      int data[5] = {1, 2, 3, 4, 5};
      array<int, 5> arr1 = {1, 2, 3, 4, 5};
      array<int, 5> arr2 = {1, 2};

      // 1. C语言风格
      for (int i = 0; i < arr2.size(); i++)
      {
            cout << arr2[i] << endl;
      }

      // 2.迭代器: 由于 it++, 所以只适用于 元素连续存储的数组
      for (auto it = arr2.begin(); it != arr2.end(); it++)
      {
            cout << *it << " " // it 需要解引用
      }

      // 3. 范围访问: (借助迭代器)
      for (auto item : arr2)
      {
            cout << item << " "; // item不需要解引用
      }


      // int data2[5] = data;  数组不可以直接赋值
      array<int, 5> arr3 = arr2; // array容器可以直接赋值 (结构体赋值)
      for (auto item : arr3)
      {
            cout << item << " "; // item不需要解引用
      }

      cout << endl;

      // int n;
      // array<int, n> arr2 = {1, 2};
      // 报错: 这个n需要在运行时确定, 而array大小需要在编译时确定


}
