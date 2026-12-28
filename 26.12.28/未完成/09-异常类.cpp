/*
std::exception      所有异常的基类
├─ std::logic_error  逻辑错误
│  ├─ std::invalid_argument     // 无效参数
│  ├─ std::domain_error         // 定义域错误  （sqrt(-1)）
│  ├─ std::length_error         // 长度错误: 对象长度超过最大限制
│  └─ std::out_of_range         // 下标越界错误
│  └─ std::future_error        // 未来的错误
└─ std::runtime_error   运行时环境错误，运行时才会出现
│  ├─ std::overflow_error       // 算术上溢错误
│  ├─ std::underflow_error      // 算术下溢错误
│  ├─ std::range_error          // 计算结果超出范围错误
│  └─ std::system_error        // 系统调用错误
│     └─ std::filesystem::filesystem_error       // 文件系统错误（C++17版本以后才出现）
└─std::bad_alloc：new 分配内存失败
└─std::bad_cast：dynamic_cast 转换失败
└─std::bad_typeid：对空指针取 typeid
└─std::bad_function_call：调用空 std::function
*/

#include <iostream>
#include <exception>

using namespace std;

int get_value(int index)
{
    int data[] = {1, 2, 3, 4, 5};
    if (index < 0 || index > 4)
    {
        throw out_of_range("index out of range");
    }
    return data[index];
}

int main() {
    try{
        int index;
        cin >> index;
        cout << get_value(index) << endl;
    }
    catch(const out_of_range &e)
    {
        cout << "out_of_range: ";
        cout << e.what() << endl;
    }
    catch(const logic_error &e)     
    {
        cout << "logic_error: ";
        cout << e.what() << endl;
    }
    catch(const exception &e)   // 等价于 catch(...)
    {
        cout << "exception: ";
        cout << e.what() << endl;
    }
    catch(...)
    {
        cout << "catch all" << endl;
    }

    // 子类的异常父类都可以完成捕获
    // 规则： 1. 先子类再父类 2. 一定要有保底的 catch(...)
    return 0;
}