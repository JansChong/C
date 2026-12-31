#include <iostream>

extern "C"
{
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>
}

using namespace std;

// 单例设计模式: 确保类有且只有一个实例对象, 并且只提供一个全局访问点
class LcdDevice
{
public:
      /**
       * 构造函数: 初始化屏幕设备
       * @param 屏幕设备文件名 "/dev/fb0"
       * @param 要写入屏幕的颜色
       */
      LcdDevice(string filename, int color)
      {
            // 打开设备文件
            this->fd = open(filename.c_str(), O_RDWR);

            this->width = 1024;
            this->height = 600;
            this->color = color;

            // 内存映射
            // void *mmap(void *start, size_t length, int prot, int flags, int fd, off_t offset);
            // 参数 start 指向欲对应的内存起始地址，通常设为 NULL，代表让系统自动选定地址，对应成功后该地址会返回。
            // 参数 prot 代表映射区域的保护方式: PROT_EXEC(可执行) PROT_READ(可读取)  PROT_WRITE(可写入) PROT_NONE(不能存取)
            // MAP_SHARED 对映射区域的写入数据会复制回文件内，而且允许其他映射该文件的进程共享。
            // 参数 fd 为 open() 返回的文件描述符，代表欲映射到内存的文件
            // 参数 offset 为文件映射的偏移量，通常设置为 0，代表从文件最前方开始对应，offset 必须是分页大小的整数倍。
            this->mmap_start = mmap(NULL, width * height * 4, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
      }

      // 委托构造函数
      LcdDevice() : LcdDevice("/dev/fb0", 0) {}

      // 析构函数
      ~LcdDevice()
      {
            close(this->fd);
            // 释放内存映射
            munmap(this->mmap_start, width * height * 4);
      }

#if 0
      // 饿汉式
      // 静态函数: 用类直接调用(不需要类的对象调用,无需实例化,即没有申请内存空间)
      // 函数的返回值类型是 LcdDevice*, 类的指针
      static LcdDevice *get_instance()
      {
            // 用静态变量lcd 来实例化对象
            // 这是函数内的静态变量, 不是对象的静态属性
            // 静态变量的特性是: 不管函数执行多少次, 静态变量只会被初始化一次、存储在数据段中不随函数结束而释放, 可以延长它的生命周期
            static LcdDevice lcd;

            // 返回这个实例化对象地址 (即静态变量的地址)
            return &lcd;
      }

#else
      // 懒汉式
      // 定义一个静态成员变量(这里是类的静态属性, 需要在类内声明,类外定义 < C++17之前标准> ), LcdDevice * 类型
      static LcdDevice *p; // LcdDevice 类型的指针 p

      // 静态函数: 用类直接调用(不需要类的对象调用,无需实例化,即没有申请内存空间)
      static LcdDevice *get_instance()
      {
            // 如果静态指针变量是空值
            if (p == nullptr)
                  // 实例化成类的对象, 获取实例对象的地址
                  p = new LcdDevice(); // 在堆上申请空间
            // 把实例对象的地址返回
            return p;

            // TODO.. 多线程场景下这个原始懒汉式不安全（多个线程同时判断 `p==nullptr`，可能 `new` 多次）。
      }

#endif

private:
      int fd;
      int color;
      int width;
      int height;
      int *mmap_start;
};

// 类内声明、类外定义
// 静态属性: LcdDevice 类型的指针 p
LcdDevice *LcdDevice::p = nullptr;

int main()
{
      // 这里只调用类的静态方法, 这里没有用变量实例化对象(也就没有申请空间, 多次调用也只是拿到返回的静态变量的内存空间)
      LcdDevice *p1 = LcdDevice::get_instance(); // 懒汉式
      LcdDevice *p2 = LcdDevice::get_instance(); // 即使多次调用, 函数内的静态变量也只会初始化一次
      LcdDevice *p3 = LcdDevice::get_instance(); // 返回实例化对象的静态变量 lcd

      // 如果懒汉式的 new LcdDevice() 申请的堆空间 没有delete!  LcdDevice实例还在,析构函数不会执行，`munmap`、`close` 不会主动调用。在长时间运行的后台程序、驱动、服务里，这是隐患。
      delete LcdDevice::get_instance(); //  记得delete 在堆上的LcdDevice实例 => delete p;

      // A方案: 程序末尾手动释放（简单）
      // B方案: 用智能指针管理
      // C方案: Meyer 懒汉式

      // 懒汉式和饿汉式的调用方式一样, 即 p1 p2 p3
      // 和饿汉式对比：饿汉式 `static LcdDevice lcd;` 是在静态存储区对象，程序退出时会正常调用析构，`munmap`、`close` 会执行。 不需要手动delete
}