#include <iostream>
using namespace std;

// RAII思想: 在构造函数中获取资源。在析构函数中释放资源。

class CFIle
{
public:
      // string 在c++中是一个类，所以需要用c_str()函数 把字符串的地址取出来
      CFIle(string filename)
      {
            this->m_fp = fopen(filename.c_str(), "r+");

            // 在c++中, 空指针一般使用 nullptr
            if (this->m_fp == nullptr)
            {
                  cout << "文件打开失败" << endl;
            }
            else
            {
                  cout << "文件打开成功" << endl;
            }
      }

      ~CFIle()
      {
            // 判断文件指针是否为空
            if (this->m_fp != nullptr)
            {
                  // 关闭文件
                  fclose(this->m_fp);
            }
      }

      void readFile()
      {
      }

private:
      FILE *m_fp;
};

int main()
{
      CFIle file("test.txt");
      file.readFile();
      return 0;
}