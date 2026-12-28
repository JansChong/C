
// 编程题：员工工资统计系统

// 题目描述
// 定义抽象基类 Employee：
class Employee
{
public:
      virtual double calculateSalary() const = 0; // 纯虚函数
      virtual void printInfo() const {            // 虚函数 输出员工姓名。¸

      };

      // 声明友元函数
      double averageSalary(const vector &employees); // 计算所有员工的平均工资。

      // 虚析构函数
      ~Employee()
      {
      }

private:
}

// 纯虚函数 double calculateSalary() const = 0;
// 虚析构函数。
// 虚函数 void printInfo() const，输出员工姓名。
// 声明友元函数 double averageSalary(const vector& employees)，计算所有员工的平均工资。
// 定义两个派生类：

// FullTimeEmployee
// 成员：string name、double baseSalary、double bonus
// 工资计算：baseSalary + bonus
// 重写 printInfo()，输出姓名、岗位和工资。

// PartTimeEmployee
// 成员：string name、double hourlyWage、int workHours
// 工资计算：hourlyWage * workHours
// 重写 printInfo()，输出姓名、岗位和工资。
// 在 main() 中：

// 创建全职员工和兼职员工。
// 使用 vector 保存对象。
// 使用 Lambda 和 for_each 输出每位员工的信息。
// 使用 Lambda 和 count_if 统计工资大于 8000 的员工人数。
// 调用友元函数计算平均工资。
// 释放所有动态对象。