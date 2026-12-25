#include <iostream>
using namespace std; 

namespace A {
      namespace B {
            int a = 10;
      }
}
// using namespace A;     
using namespace A::B;

namespace {
      int data = 200;
}
// 匿名空间 == 文件私有 (只能在当前文件内使用, 比如不同页面有相同的生命周期函数)
// 访问方式 == 直接访问(类似于全局变量)
// 多个匿名空间 == 自动合并
// 匿名空间在效果上等价于static, C++更推荐使用匿名空间, c语音只能使用static



int main() {
      // cout << A::B::a << endl;  // 没有 using
      // cout << B::a << endl; // 只using了A
      cout << a << endl; // 10 using了A和B  

      cout << data << endl; // c++ 的 std 内置了一个data, 所以编译可能会报错

      // 全局函数 std::data‌：C++17 起提供的通用工具，能对容器、原生数组、initializer_list 统一取指针，写泛型代码时更方便
}