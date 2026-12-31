#include <iostream>
#include <map>
using namespace std;

int main()
{
    // map<键类型,值类型> 容器名;
    // map<int, string> m; // 键类型为int,值类型为string 默认是升序
    // map<int, string, greater<int>> m; // 键类型为int,值类型为string 默认是降序

    // 方法1: 在定义容器时直接完成初始化
    map<int, string> m1 = {
        {1, "张三"}, 
        {2, "李四"}, 
        {3, "王五"},
        // {3, "赵六"} // key重复不会触发语法错误, 只是会舍弃这个key重复的元素
    };


    // 方法2. 用pair
    m1.insert(pair<int, string>(4, "张三"));
    m1.insert(pair<int, string>(5, "六六"));

    // 方法3. 用函数make_pair
    m1.insert(make_pair(9, "九九"));

    // 方法4. 用[]
    // 是因为key是不允许重复的
    m1[7] = "七七";
    // cout << m1[8] << endl; // 缺点: 如果key不存在, 则会自动创建一个key, 并赋值为默认值
    // for(auto it: m1)
    // {
    //     cout << it.first << " " << it.second << endl;
    // }

    // 查找
    // auto it = m1.find(4);      // find的查找是以key为查找条件的
    // if(it == m1.end())
    // {
    //     cout << "没有找到" << endl;
    // }
    // else
    // {
    //     cout << it->first << " " << it->second << endl;
    // }

    // 删除
    // m1.erase(4);  指定key的值来删除

    // auto it = m1.find(5);
    // if(it != m1.end())
    //     m1.erase(it);   // 通过迭代器删除

    m1.erase(m1.begin(), m1.find(4)); // 删除区间内的元素,左闭右开
    for(auto it: m1)
    {
        cout << it.first << " " << it.second << endl;
    }

    // 其他常用接口:
    // size()  empty()  clear()

    return 0;
}

/*
    map容器:    是set容器的升级版本
    set 只有键(每个元素只有一个成员)
    map 有键和值(每个元素有两个成员,分别为:first(key键) second(value值))
    map也是关联式容器,底层同样也是红黑树,默认也是按升序排列
    map头文件:    #include <map>

    特点:
        1. map中的key具备唯一性,不能重复,但是value可以重复
        2. map的成员是pair结构, pair内部组成:<key,value>
        3. map中的元素也会自动排序
        4. map中的key不允许被修改,但是value可以被修改
*/