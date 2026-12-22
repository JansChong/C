
#include <iostream>
using namespace std;

// 定义一个类
class Student
{
public: // 公有
      void set_name(string param)
      {
            name = param;
      }

      void set_age(int param)
      {
            age = param;
      }

      void set_sex(int param)
      {
            sex = param;
      }

      void learn(string name)
      { // 定义一个名为learn的函数，接收一个字符串类型的参数name
            cout << name << " 正在学习" << endl;
      }

      void sleep(string name)
      {
            cout << name << " 正在睡觉" << endl;
      }

      void eat(string name)
      {
            cout << name << " 正在吃饭" << endl;
      }

protected: // 保护 - 子类、类内 可以使用
private:   // 私有 - 只允许类内访问
      // 成员变量
      string name;
      int age;
      int sex; // 0 - 男 1 - 女
};

int main()
{

      Student zhangsan;
      zhangsan.set_name("张三");
      zhangsan.set_age(18);
      zhangsan.set_sex(0);
      zhangsan.learn("张三"); // 张三 正在学习
      zhangsan.eat("张三");   // 张三 正在吃饭
      zhangsan.sleep("张三"); // 张三 正在睡觉

      Student lisa;
      lisa.set_name("丽莎");
      lisa.set_age(18);
      lisa.set_sex(1);
      lisa.learn("丽莎"); // 丽莎 正在学习s
      lisa.eat("丽莎");   // 丽莎 正在吃饭s
      lisa.sleep("丽莎"); // 丽莎 正在睡觉s
}