#include <iostream>
#include <set>
using namespace std;

int main()
{
    set<int> s1;    // 默认是升序
    // set<int> s2 = {2,4,6,8,10,1,3,5};    
    // set<int, greater<int>> s2 = {2,4,6,8,10,1,3,5};   
    
    // 1. 插入元素
    s1.insert(10);
    s1.insert(1);
    s1.insert(5);
    s1.insert(2);
    s1.insert(3);
    // s1.insert(4);   // 如果插入的元素已经存在，则插入失败(不是语法错误)
    

    // s1.begin() = 100; 编译报错,set元素是只读的,不允许被修改

    // 2. 删除元素
    // s1.erase(2);    // 按值删除,这里删除值为2的元素
    // s1.erase(s1.begin());    // 按迭代器删除,删除第一个元素
    // 3. 查找find
    // auto item = s1.find(5); // find查找值为4的元素,如果有,那么将返回对应位置的迭代器
    // if (item == s1.end())
    // {
    //     cout << "没有找到" << endl;
    // }
    // else
    // {
    //     s1.erase(item);
    // }

    // 区间删除, 左闭右开
    // s1.erase(s1.begin(), s1.find(4));
    
    for(auto it: s1)
    {
        cout << it << " ";
    }
    cout << endl;
        
    // 其它常用接口:
    // s1.empty();   // 判断是否为空
    // s1.size();    // 返回元素个数
    // s1.clear();   // 清空
    // s1.count(2);   // 统计set容器内值为2的元素有几个?,返回值为0(没有当前这个元素)或1(有)

    // s1.lower_bound(x):返回第一个>=x的迭代器
    // auto it = s1.lower_bound(5);
    // if (it != s1.end())
    //     cout << *it << endl;

    // s1.upper_bound(x):返回第一个>x的迭代器
    auto it = s1.upper_bound(5);
    if (it != s1.end())
        cout << *it << endl;
    return 0;
}


/*
    set容器: 关联式容器, 底层是红黑树（平衡二叉搜索树）
    头文件： #include <set>

    特点：
    1. 元素会自动排序，默认顺序从小到大（升序）
    2. 元素唯一，就是不可以被重复
    3. 不支持随机访问（不能像数组那样[i]指定访问任何一个元素）
    4. 迭代器的权限是只读的，不允许通过迭代器修改元素
*/

