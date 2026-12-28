// operator [ˈɒpəreɪtə（r）]


// 返回值 operator运算符(参数列表)
// {
//      //操作流程
// }

// 例子:重载一个 struct data 类型的结构体 相加的运算符
// struct data operator+(struct data a, struct data b)
// {
//       // 实现运算操作
// }

#include <iostream>
using namespace std;

// 自定义一个数据类型
struct data
{
      int value;
};

// 重载两个结构体相加的运算符
struct data operator + (struct data a, struct data b)
{
      cout << "哈哈哈,运算符被我重载啦" << endl;

      // 函数返回 struct data 结构体, 声明一个该类型的返回值
      struct data tmp;

      // 运算
      tmp.value = a.value + b.value;

      // 返回值的类型是可以自定义的
      
      // 这里返回 struct data 
      return tmp;

}

int main()
{
      // 结构体 a
      struct data a;
      a.value = 100;

      // 结构体 b
      struct data b;
      b.value = 200;

      // 两个结构体相加
      struct data sum = a + b; // operator+(a, b) => 返回 struct data 

      cout << sum.value << endl;
}
