
// stream [striːm] 流


#include <iostream> // io 流
#include <fstream> // file 流

using namespace std;


int main()
{
      fstream file("test.txt", ios::in | ios::out | ios::binary); // 以二进制流 打开文件
      /**
       * ios::in  以读方式打开文件
       * ios::out  以写方式打开文件
       * ios::app  以追加方式打开文件
       * ios::ate  以读写方式打开文件, 文件指针指向文件末尾
       * ios::trunc 如果文件存在, 则清空文件(截断)
       * ios::binary 以二进制模式打开文件，不做文本换行符转换
       * - 文本模式：Windows 下 `\n` 和 `\r\n` 自动转换；
       * - binary 模式：原样读写字节，适合图片、结构体、音频等。
       * 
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
