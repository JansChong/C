#include <iostream>

#include <fstream>

using namespace std;


int main()
{
      fstream file("test.txt", ios::in | ios::out); // 打开文件
      /**
       * ios::in  以读方式打开文件
       * ios::out  以写方式打开文件
       * ios::app  以追加方式打开文件
       * ios::ate  以读方式打开文件, 文件指针指向文件末尾
       * ios::trunc 如果文件存在, 则清空文件(截断)
       * 此时, file是文件描述符
       */

      if (file.is_open()) // 判断文件是否打开成功
      {
            // <<  用重定向符 写入数据
            file << "helloworld" << 123 << 3.45 << endl; // 写入文件

            // 移动文件读写指针
            file.seekg(0, ios::beg); // 将文件指针移动到文件开头
            // ios::beg  文件开头
            // ios::cur  文件当前位置
            // ios::end  文件末尾

            // 此时光标在头部 写入数据: 会从头覆盖数据
            file << "appletree" << 456 << 6.78 << endl; // 写入文件

            // 定义变量, 从文件中读取数据
            string str;
            int a;
            float b;
            file >> str >> a >> b; // 读取文件, 从文件写入变量
            cout << str << " " << a << " " << b << endl; // 输出
            
      }

      file.close(); // 关闭文件

      return 0;
}

// 作业:
// 查询string相关知识点
// using在c++11版本之后引入了什么新的特性
// 总结引用和指针的区别
// 通过文件流, 实现对一个文件的拷贝