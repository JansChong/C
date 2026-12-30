#include <exception>
#include <iostream>
using namespace std;

class MyException : public exception{
public:
    MyException() = default;
    ~MyException() = default;
    // noexcept 是 C++11 引入、放在函数声明上的说明符，
    // 成员函数上用它主要做两件事：1.告知编译器这个函数承诺不会抛出异常，同时影响重载、移动语义、标准库容器行为。
    const char* what() const noexcept override {
        return "数值超过999 or 小于0";
    }
};

class BigInt{
private:
    int val;
public:
    BigInt() = default;
    BigInt(int v):val(v){}
    ~BigInt() = default;

    BigInt operator+(const BigInt& b)
    {
        BigInt c; // 临时对象
        c.val = this->val + b.val;
        if(c.val < 0 || c.val > 999)
        {
            throw MyException();
        }
        return c;
    }

    void operator+=(const BigInt& b)
    {
        this->val += b.val;
        if(this->val < 0 || this->val > 999)
        {
            throw MyException();
        }
        return;
    }

    friend ostream& operator<<(ostream& os, const BigInt& b);
};

ostream& operator<<(ostream& os, const BigInt& b)
{
    os << b.val;
    return os;
}

int main()
{
    int a,b;
    cin >> a >> b;
    try{
        BigInt c(a);
        BigInt d(b);
        c += d; // 记住： 运算符是函数，运算符前面的是第一个参数，运算符后面的是第二个参数
        cout << c << endl;
    }
    catch(const MyException& e)
    {
        cout << e.what() << endl;
    }
    catch(...)
    {
        cout << "未知错误" << endl;
    }
}