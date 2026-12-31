#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

/*
    find_if算法:
    作用: 在给定范围内[first,last),去寻找第一个满足条件的元素
    如果找不到,将返回的是last
    如果找到了,将返回的是对应元素的迭代器

*/

int main()
{
    vector<int> v = {2, 4, 6, 7, 8, 9, 10};

    // 使用all_of判断v中的所有元素是否都是偶数
    auto it = find_if(v.begin(), v.end(), [](int val) { 
        return val % 2 != 0; 
    });

    // 进行判断: 如果it不是v.end(),说明找到了
    if (it != v.end())
    {
        cout << "找到了,值为:" << *it << endl;
    }
}

/*
    算法分类:
    1. 查找类
        find
        find_if
        count:     统计给定范围内等于给定值的元素个数
        count(v.begin(), v.end(), 10);  // 统计整个容器中值为10的元素个数
        count_if:  统计给定范围内满足条件的元素个数
        count_if(v.begin(), v.end(), [](int val) { return val < 60; }); // 统计整个容器中满足条件的元素个数
    2. 排序类
        sort: 默认排序是升序,但是也可以像 greater<int> 这样指定降序
            sort(v.begin(), v.end());   升序
            sort(v.begin(), v.end(), greater<int>); 降序
        reverse: 反转
            reverse(v.begin(), v.end());
        unique: 去重(连续重复)
    3. 修改类
        copy: 把给定范围内的元素复制到目标位置, 限制:目标容器要有足够的空间
            copy(v.begin(), v.end(), v2.begin()); // 将v中的元素复制到v2的开头
        fill
            fill(v.begin(), v.end(), 0); // 将v中的所有元素都赋值为0
        replace: 将给定范围内的元素替换为指定值
            replace(v.begin(), v.end(), 0, 10); // 将v中所有值为0的元素替换为10
    4. 删除
        remove: 将给定范围内的元素删除, 限制:删除的元素不能影响容器的大小
    5. 比较
        max_element: 查找给定范围内的最大值的迭代器
            auto it = max_element(v.begin(), v.end()); 
        min_element: 查找给定范围内的最小值的迭代器
            auto it = min_element(v.begin(), v.end());
        equal: 比较两个容器是否全相等
            equal(v1.begin(), v1.end(), v2.begin()); // 比较v1和v2是否全相等
*/