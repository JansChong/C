#include <iostream>

using namespace std;

int main()
{

      int a = 1;
      static int b = 1;

      int arr[] = {1, 2, 4, 8, 16, 32, 64, 128};

      auto app = [=]()
      {
            // a += 10; // 报错

            b += 10; // 全局和静态变量可以改
            cout << a << endl;
            cout << b << endl;

            int sum = 0;
            for (int i = 0; i < sizeof(arr) / sizeof(int); i++)
            {
                  sum += arr[i];
            }

            cout << sum << endl;
      };

      app();
}
