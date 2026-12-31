/*
    STL算法:专门针对于STL容器设计的一些功能函数
    头文件: #include <algorithm>

    特点: 大多的算法都是依靠迭代器来完成工作的,不直接接触容器,所以算法的通用性很强

    算法分类:
    1. 查找类
    2. 排序类
    3. 修改类
    4. 删除
    5. 比较

    for_each算法: 
    作用:遍历一个区间[first,last)内的元素,并对每个元素执行func操作
    简单来说: 它已经把内部的循环框架已经封装好了,而我们只需要让每个元素该干什么即可.
*/
#include <iostream>
#include <algorithm>
#include <list>

using namespace std;

void func(int &val)
{
    val+=10;
    return;
}

int main()
{
    list<int> st = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    for (auto it:st)
    {
        cout << it << " ";
    }
    cout << endl;

    auto it1 = find(st.begin(), st.end(), 3);
    auto it2 = find(st.begin(), st.end(), 8);
    // for_each(it1, it2, func);
    for_each(it1, it2, [](auto &a){
        a+=10;
    });
    for (auto it:st)
    {
        cout << it << " ";
    }
    cout << endl;
}

