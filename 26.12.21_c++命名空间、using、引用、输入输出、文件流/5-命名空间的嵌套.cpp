#include <iostream>
using namespace std; // 我要使用命名空间 std 内的所有内容 (也就是把std中的所有东西复制了一遍放到当前文件中)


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
// 匿名空间 == 文件私有 (只能在当前文件内使用, 类似于static, 比如不同页面有相同的生命周期函数)
// 访问方式 == 直接访问(类似于全局变量)
// 多个匿名空间 == 自动合并
// 匿名空间在效果上等价于static, C++更推荐使用匿名空间, c语音只能使用static



int main() {
      // cout << A::B::a << endl;  // 没有 using
      // cout << B::a << endl; // 只using了A
      cout << a << endl; // using了A和B

      cout << data << endl; // c++内置了一个data, 所以编译可能会报错
}