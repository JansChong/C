/**
 * 独占智能指针: unique_ptr
 * 头文件: #include <memory>
 * 一块堆内存: 同一时间,只能被唯一一个智能指针管理, 所有权唯一, 不允许出现第二个
 *
 * 核心规则:
 *    1. 不能出现拷贝: 不能把一个独占智能指针赋值给另一个独占智能指针
 *    2. 所有权唯一: 一块堆内存只能被唯一一个智能指针管理
 *    3. 智能指针被销毁时，会自动释放它管理的堆内存
 *
 */

#if 1
// AI代码
#include <iostream>
#include <memory> // unique_ptr 在这个头文件里
using namespace std;

class Student
{
public:
      string name;
      Student(string n) : name(n) { cout << name << " 出生了" << endl; }
      ~Student() { cout << name << " 销毁了" << endl; }
      void hello() { cout << "我是 " << name << endl; }
};

int main()
{
      // ① 创建：推荐用 make_unique，自动 new，不用写 delete
      unique_ptr<Student> p = make_unique<Student>("小明");

      // ② 使用：和普通指针一样，用 -> 和 *
      p->hello();              // 调成员函数
      cout << p->name << endl; // 访问成员

      // ③ 不能拷贝，下面这行会编译报错
      // unique_ptr<Student> p2 = p;   // 错误：所有权不能同时给两个人

      // ④ 要换主人，必须“转移”，用 std::move
      unique_ptr<Student> p2 = std::move(p); // 所有权交给 p2
      cout << (p == nullptr) << endl;        // 1，说明 p 已经空了

      p2->hello(); // 现在只有 p2 能用

      return 0; // 出作用域，p2 自动 delete，打印“小明 销毁了”
} // 全程没写一个 delete

// 几个常用的操作: 
unique_ptr<int> q = make_unique<int>(42);

cout << *q << endl;        // 取值：42
cout << q.get() << endl;   // 拿里面的裸指针，只看不用管

q.reset(new int(99));      // 换一个对象管，旧的自动释放
int *raw = q.release();    // 放弃管理权，把指针还给你（之后要自己 delete）
delete raw;

if (q) { }                 // 可以直接判断是否为空




#elif 0
// 上课代码
#include <iostream>
#include <memory>
using namespace std;

class Base
{
public:
      int *p;
      Base()
      {
            cout << "Base构造" << endl;
            p = new int[10];
      }
      ~Base()
      {
            cout << "Base析构" << endl;
            delete[] p;
      }
      void show() { cout << "Base::show()" << endl; }
};

int main()
{
      unique_ptr<Base> ptr(new Base);
      // // 定义了一个类型为Test实例, 名字为ptr的独占式智能指针
      // unique_ptr<Base>: 模板类, 指定模板类中的T类型为Base
      // new Base: 用户自己选择申请的堆内存的大小, 把地址给了 ptr 中的 T类型指针

      // 使用智能指针 (-> 这个是被重载过, 所以可以指针使用)
      ptr->show();
      /**
       * 普通的运算符, 一般情况下只需要调用一次就结束了
       * operator->: 编译器会循环执行operator->函数, 直到拿到原生堆空间的地址
       * 虽然这里只有一个-> , 但是会触发链式调用, 在底层会自动继续追加 ->, 直到拿到原生堆空间的地址
       */
      ptr->p[0] = 100; // 也就是说, ptr先找到Base, 再找到 p

      // unique_ptr<Base> ptr2 = ptr; // 独占指针无法拷贝构造

      // move: 把ptr中的T类型指针, 移交给ptr2中的T类型指针, 转移之后, ptr中的T类型指针为空
      unique_ptr<Base> ptr2 = move(ptr); // 移交独占指针的所有权
      ptr2->show();

      return 0;
}

#endif