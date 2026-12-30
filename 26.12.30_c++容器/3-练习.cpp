/**
 * 使用vector保存学生成绩,
 * 1. 从键盘上获取学生的成绩, 保存到vector中, 以-1结束
 * 2. 遍历所有成绩
 * 3. 计算平均分 (保留2位小数)
 * 4. 统计不及格(<60), 优秀(>=90) 的人数
 * 5. 在没有输入任何成绩时 (keycode == -1 && size() == 0), 捕获/判断, 输出提示: 没有有效成绩
 * 6. 成绩范围控制、捕获异常
 */


 
#include <iostream>
#include <vector>
using namespace std;


int main()


