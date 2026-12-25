#include <iostream>
using namespace std;

int main()
{
      
      // 输出:
      int a = 10;
      cout << a << endl; // 输出a的值

      string str = "hello";
      cout << str << endl; // 输出str的值

      float f = 3.14;
      cout << f << "\t" << str << "\n" << a << endl; // 输出f的值


      // 输入:
      cin >> a; // 输入a的值, a定义的是整形
      cin >> str; // 输入str的值, str定义的是字符串
      cin >> f; // 输入f的值, f定义的是浮点型
      cout << f << "\t" << str << "\n" << a << endl; // 输出f的值

      // 一次行输入多次
      cin >> a >> str >> f; // 输入 10 hello world 3.14的话, world会被当成float
      cout << f << "\t" << str << "\n" << a << endl; // 输出f的值

      char buf[1024] = {0};
      cin.getline(buf, 1024); // 输入str的值, 类似fgets(), 空格也会被保留
      cout << buf << endl; // 输出buf的值

      return 0;
}