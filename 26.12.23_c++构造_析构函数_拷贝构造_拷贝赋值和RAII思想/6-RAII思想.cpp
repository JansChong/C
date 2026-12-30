#include <iostream> // cout
#include <cstdio>   // fopen / fclose / fread / fwrite / FILE
#include <string>   // std::string
using namespace std;

// RAII思想: 在构造函数中获取资源。在析构函数中释放资源。

class CFile
{
private:
      // FILE * 是一个文件流指针(结构体)，存储了文件的一些信息， 包括文件描述符  fp->_fileno
      File *_file;

public:
      // 有参构造, 返回文件流指针(可读写)
      CFile(const string &file_path)
      {
            _file = fopen(file_path.c_str(), "r+");
            if (_file == nullptr)
            {
                  cout << "文件打开失败" << endl;
            }
      }
      // 析构, 释放文件流指针(可读写)
      ~CFile()
      {
            if (_file)
            {
                  fclose(_file);
            }
      }

      // 禁止拷贝，防止双析构关闭
      CFile(const CFile &) = delete;
      CFile &operator=(const CFile &) = delete;

      // 公有属性: 读取文件 接收一个缓冲区buf 参数
      void readFile(char *buf)
      {
            if (!_file)
                  return;
            // fread(buf, 大小, 块, 要读取的文件路径);
            fread(buf, 1024, 1, _file);
      }
      void writeFile(char *buf)
      {
            if (!_file)
                  return;
            // fwrite(buf, 大小, 块, 要写入的文件路径);
            fwrite(buf, 1024, 1, _file);
      }
};

int main()
{

      // 1. 有参构造, 返回文件流指针(可读写)
      // 2. 析构, 释放文件流指针(可读写)
      // 3. 公有属性: 读取文件
      // 4. 公有属性: 写入文件

      // 两个实例对象: 1读 1写
      CFile f1("./1.txt");
      CFile f2("./2.txt");

      // 文件缓冲区
      char buf[1024];

      // 将1.txt中的内容, 读取到文件缓冲区 buf
      f1.readFile(buf);

      // 将文件缓冲区 buf中的内容, 写入 2.txt
      f2.writeFile(buf);
}