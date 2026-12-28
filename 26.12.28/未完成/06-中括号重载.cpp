#include <iostream>
using namespace std;

class Array{
private:
    
    int size;
public:
    int *arr;
    Array(int size):size(size){
        arr = new int[size];
    }

    ~Array(){
        delete[] arr;
    }

    int & operator[](int index){
        return this->arr[index];
    }

    void operator=(Array &a)
    {
        for(int i = 0; i < size; i++)
        {
            this->arr[i] = a.arr[i];
        }
    }
};

int main()
{
    Array a1(10);
    a1.arr[0] = 1;

    a1[1] = 2;  // a1.operator[](1) = 2; 等价于 this->arr[index] = 2;

    Array a2(10);
    a2 = a1;    // a2.operator=(a1); 
    cout << a2[1] << endl;
}