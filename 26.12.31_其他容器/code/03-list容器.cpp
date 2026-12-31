#include <iostream>
#include <list>
#include <algorithm>

using namespace std;

int main()
{
    // 1. 定义及初始化
    list<int> st1;
    list<int> st2(3, 5);        // 初始化3个元素,每个元素都是5
    list<int> st3{1,2,3,4,5};   // 初始化五个节点,节点的数据依次为:1\2\3\4\5

    // 2. 插入
    // 2.1 尾插
    st3.push_back(6);
    st3.push_back(7);
    // 2.2 头插
    st3.push_front(8);
    st3.push_front(9);
    // 2.3 指定位置插入
    st3.insert(st3.begin(), 99);
    st3.insert(st3.end(), 88);
    auto it = find(st3.begin(), st3.end(), 6);  // list容器没有自身的find成员函数,所以只能借用STL算法中的find函数
    if (it != st3.end())
    {
        st3.insert(it, 77);
    }

    // 3. 删除节点
    // 3.1 尾删
    st3.pop_back();
    st3.pop_back();
    // 3.2 头删
    st3.pop_front();
    st3.pop_front();
    // 3.3 指定位置删除
    st3.erase(st3.begin());
    it = find(st3.begin(), st3.end(), 5);
    it--;   // 不能使用: it + x or it - x
    // list容器中的迭代器只支持两种: ++ --
    st3.erase(it);
    for (auto i : st3)
    {
        cout << i << " ";
    }
    cout << endl;

    // list容器专属的成员函数:
    // st3.sort();      -->  链表的排序(比STL算法中的sort高效)
    // st3.reverse();   -->  链表的反转
    // st3.unique();    -->  删除连续重复的元素(一般情况:先sort排序,之后再unique删除)
    // st3.splice(pos, other);  // 把一个list的元素转移到当前链表的pos前面,转移后原链表会清空

    // 基础工具函数
    // st3.clear();     清空链表
    // st3.empty();     判断链表是否为空
    // st3.size();      返回链表节点的个数
    // st3.front();     获取第一个元素
    // st3.back();      获取最后一个元素

    return 0;
}

/*
    list容器: 是一种序列式容器,底层是双向循环链表
    list容器的特点:
        1. 每个节点保存数据+指针(前驱\后继)
        2. 不支持随机访问,只能通过迭代器访问

    list头文件: #include <list>
*/