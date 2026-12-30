
#include <iostream>
using namespace std;

template <typename T1, typename T2>
class Base
{
private:
      T1 first;
      T2 second;

public:
      Base(T1 a, T2 b) : first(a), second(b) {}
      Base() = default;
      ~Base() = default;

      void show(); // 类内声明不需要额外添加T声明, 类外定义要添加template声明, 且绑定类时也要绑定T参数 (Base<T1, T2>::)

      void set(T1 a, T2 b); // 传参数则正常写
};

// 类内声明 类外定义, 怎么区分 T1 T2?
// 类外定义要添加template声明, 且绑定类时也要绑定T参数 (Base<T1, T2>::)
template <typename T1, typename T2>
void Base<T1, T2>::show()
{
      cout << sizeof(T1) << endl;
      cout << sizeof(T2) << endl;
}

template <typename T1, typename T2>
void Base<T1, T2>::set(T1 a, T2 b)
{
      this->first = a;
      this->second = b;
}

int main()
{
      Base(int, double) t1(10, 3.14);
      t1.show();
}