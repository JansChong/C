#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

/*
    all_of算法:
    作用: 判断范围内[first,last)的所有元素是否都满足给定的条件
    如果全部满足返回true,否则返回false

*/

int main()
{
    vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // 使用all_of判断v中的所有元素是否都是偶数
    bool ret = all_of(v.begin(), v.end(), [](int val) { 
        return val % 2 == 0; 
    });

    // 如果目标中所有的成员都符合条件,那么最终返回true
    if (ret)
    {
        cout << "v中的所有元素都是偶数" << endl;
    }
    else
    {
        cout << "v中存在不是偶数的元素" << endl;
    }
}
