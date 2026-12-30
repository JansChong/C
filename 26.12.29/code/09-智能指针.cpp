/*
    int *p = new int[10];
    delete [] p;

    我们期望：
    1. 这个指针要存放在类中
    2. 借助RAII思想，自动申请/释放资源
    3. 使用对象里面的这个指针，我们不想再借助对象来调用
*/

#include <iostream>
using namespace std;

template <typename T>
class Test{
private:
    T *p;
public:
    Test(T *ptr): p(ptr){  }
    ~Test(){ delete [] p; }
    T &operator[](int i){ return *(p+i); }
};

int main()
{
    Test<int> t;
    // *(t.p+0) = 10;  // t.p[0] = 10;
    t[0] = 10;

    Test t2 = t;
}