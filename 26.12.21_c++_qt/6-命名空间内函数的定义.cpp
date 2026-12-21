#include <iostream>
using namespace std;

namespace A
{
      int show(void); // 函数声明

      // int show(void)
      // {
      //       cout << "show() in namespace A" << endl;
      //       return 0;
      // }
}
using namespace A;

// 思考: 命名空间外面定义的函数, 和命名空间里面的函数声明, 有没有关系。
// 没有关系，它们是两个不同的函数,  
// 代码里其实有两个`show`, 命名空间内的函数声明, 声明的是命名空间内的 A::show()
// 但是下面定义的, 其实是 全局命名空间里的 ::show() ，并不是 A::show()  的实现。
//  ::show()    全局函数，已经定义
// A::show()    命名空间 A 中的函数，只有声明，没有定义 
// int show(void)
// {
//       cout << "show() in namespace A" << endl;
//       return 0;
// }

// 核心规则: 如果想要在命名空间外定义命名空间内的函数, 需要在命名空间内声明改函数, 在命名空间外定义该函数时需要加上 命名空间::
int A::show(void)
{
      cout << "show() in namespace A" << endl;
      return 0;
}


int main(void)
{ 
      // show();  // 报错:error: call to 'show' is ambiguous (调用“show”是模糊的)

      show();  // 调用全局命名空间里的 show()
}




