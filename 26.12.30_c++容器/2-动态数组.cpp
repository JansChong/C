/**
 * 动态数组
 * 相比较于array: 可以自动扩容, 自动管理内存
 *
 * 头文件: #include <vector>
 */

#include <iostream>
#include <vector>
using namespace std;

int main()
{
      vector<int> data1 = {1, 2, 3, 4, 5}; // 动态数组,不需要指定大小
      vector<int> data2 = {1, 2};          // 动态数组,不需要指定大小

      for (auto i : data2)
      {
            cout << i << " ";
      }
      cout << endl;

      cout << data1.size() << endl; // 5
      cout << data2.size() << endl; // 2

      // 为防止在有限空间中, 无限的增加数组元素
      // 预留
      vector<int> data3;
      data3.reserve(10);            // 预留10个int的空间 (只是预留, 不是实际分配)
      cout << data3.size() << endl; // 仍为 0

      data3[0] = 1; // 无法通过这种方式给动态数组赋值
      data3[1] = 2;
      data3[2] = 3;
      for (auto i : data3)
      {
            cout << i << " "; // 输出仍然为空
      }
      cout << endl;

      // 追加: (尾插) push_back;
      data3.push_back(1);
      data3.push_back(2);
      data3.push_back(3);
      for (auto i : data3)
      {
            cout << i << " "; // 1,2,3
      }
      cout << endl;

      // 指定位置插入: 在指定位置前面插入一个元素, 后面如果有元素, 则整体后移
      // insert() 函数
      data3.insert(data3.end(), 5);       // 1,2,3,5
      data3.insert(data3.begin(), 6);     // 6,1,2,3,5
      data3.insert(data3.begin() + 2, 4); // 6,1,4,2,3,5
      for (auto i : data3)
      {
            cout << i << " "; // 6,1,4,2,3,5
      }
      cout << endl;

      // 支持通过赋值形式直接给data4初始化
      vector<int> data4 = data3;
      for (auto i : data3)
      {
            cout << i << " "; // 6,1,4,2,3,5
      }
      cout << endl;

      // vector 合并
      vector<int> data5 = {1, 2, 3, 4, 5};
      vector<int> data5 = {6, 7, 8, 9, 10};
      data5.insert(data5.end, data6.begin(), data6.end()); // 将data6中的元素加入到data5中
      for (auto i : data5)
      {
            cout << i << " "; //
      }
      cout << endl;

      vector<int> data7 = {1, 2, 3, 4, 5};
      data7.insert(data7.end(), 3, 6); // 往尾巴插入3个6
      for (auto i : data5)
      {
            cout << i << " "; //
      }
      cout << endl;

      data7.erase(data7.begin());                    // 删除第一个
      data7.erase(data7.begin(), data7.begin() + 2); // 删除第一个和第二个元素, 左闭右开, ( 类似于slice(start, end) )
      data7.pop_back(); // 删除最后一个元素
      data7.clear(); // 清空所有元素

      // empty() 判断是否为空
      // remove 
      // C++ 强制类型转换

      return 0;
}