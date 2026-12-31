// Created on iPad.


/*
    
    set容器：关联式容器，底层是红黑树（平衡二叉搜索树）
    头文件：#include <set>
    特点：
    1. 元素会自动排序，默认顺序从小到大（升序），  greater<int>降序
    2. 元素唯一，就是不可以被重复
    3. 不支持随机访问（不能像数组那样［i］指定访问任何一个元素）
    4. 迭代器的权限是只读的，不允许通过迭代器修改元素

    总结： C++ set 是有序、去重的关联容器，元素默认按升序排列，不允许重复。
*/

/*
    练习：输入若干数字，输入-1停止，自动去重并完成降序输出
*/

#include <iostream>
#include <set>
#include <functional> // greater用
using namespace std;

int main() {
    set<int, greater<int>> s1; // 空集合，降序

    int keycode = 0;

    while(cin >> keycode){ // 键盘输入数字: 只在读取失败或EOF时退出， 读取失败： int输入非数字
        if(keycode == -1) break; // 输入-1时也退出
        s1.insert(keycode); // 插入set容器
    }

    for(int a : s1){
        cout << a << endl;
    }
    
    return 0;
}