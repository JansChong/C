#include <iostream>
#include <cstdio> 
#include <string>

extern "C"
{
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
}

using namespace std;

class FileCopy
{
public:
      FileCopy(string src, string dst)
      {
            this->fp1 = fopen(src.c_str(), "r");  // 打开只读文件，该文件必须存在。
            this->fp2 = fopen(dst.c_str(), "w+"); // 写文件, 清空内容, 不存在就创建文件。
      }
      ~FileCopy()
      {
            fclose(this->fp1);
            fclose(this->fp2);
      }

      void copy()
      {
            char buf[1024] = {0};
            fread(buf, 1024, 1, this->fp1);
            fwrite(buf, strlen(buf), 1, this->fp2);
      }

private:
      FILE *fp1;
      FILE *fp2;
};

int main()
{
      FileCopy m("./1.txt", "./2.txt");
      m.copy();

      return 0;
}