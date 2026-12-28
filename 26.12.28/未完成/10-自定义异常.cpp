#include <iostream>
using namespace std;

class MyException : public exception{
private:
    string msg;
public:
    explicit MyException(const string &s):msg(s){}
    ~MyException() = default;
    // noexcept 是 C++11 引入、放在函数声明上的说明符，
    // 成员函数上用它主要做两件事：1.告知编译器这个函数承诺不会抛出异常，同时影响重载、移动语义、标准库容器行为。
    const char* what() const noexcept override {
        return msg.c_str();
    }
};

int main()
{
    try{
        throw MyException("自定义异常");
    }
    catch(const MyException &e)
    {
        cout << e.what() << endl;
    }
    catch(...)
    {
        cout << "未知异常" << endl;
    }
}