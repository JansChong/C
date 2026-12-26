#include <iostream>
using namespace std;

class Shape
{
public:
      /**
       * 求面积
       */
      virtual int getArea() = 0;
};

// 矩形
class Rectangle : public Shape
{
public:
      //初始化列表
      Rectangle(int a, int b) : width(a), height(b) {};
      /**
       * 求面积
       * @param width 宽度
       * @param height 高度
       * return 面积
       */
      virtual int getArea()
      {
            int area = width * height;
            return area;
      }

private:
      int width;
      int height;
};

// 圆形
class circle : public Shape
{
public:
      /**
       * 求面积
       * @param radius
       * return 面积
       */
      virtual int getArea(int radius, int temp)
      {
            int area = 3.14 * radius * radius;
            return area;
      }
};

// 三角
class triangle : public Shape
{
public:
      /**
       * 求面积
       * @param width 宽度
       * @param height 高度
       * return 面积
       */
      virtual int getArea(int width, int height)
      {
            int area = (width * height) / 2;
            return area;
      }
};

int main()
{

      // Shape *A = new rectangle;
      // cout << A->getArea(2, 4) << endl;

      Shape *area[3] = {new rectangle, new circle, new triangle};

      // 矩形
      cout << "2x4的矩形面积为: " << area[0]->getArea(2, 4) << endl;

      // 圆形:
      cout << "半径为4的圆形面积为: " << area[1]->getArea(4, 0) << endl;

      // 三角:
      cout << "宽为4, 高为2 的三角形面积为: " << area[2]->getArea(4, 2) << endl;
}


