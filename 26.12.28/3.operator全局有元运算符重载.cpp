#include <iostream>
using namespace std;

class base
{
public:
      base() {}

      // base(int val): val(val){ }
      // 等价于
      base(int val)
      {
            this->val = val;
      }
      void show()
      {
            cout << val << endl;
      }

private:
      int val;

      // 全局友元重载
      // 声明为友元函数 => 实例a + 实例b => 返回 base 类型
      friend base operator+(base a, base b);
};

// 重载base类的+法运算符
base operator+(base a, base b)
{
      // 函数返回 base 类型
      base tmp;

      // 两个实例中的val 相加
      tmp.val = a.val + b.val;

      // 函数返回 base 类型
      return tmp;
}

int main()
{

      // 实例化对象
      base a(100);
      base b(200);

      // 实例相加, 返回 base 类型
      base sum = a + b;

      // 输出 sum 实例对象的值
      sum.show();

      return 0;
}

