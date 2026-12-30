#include <exception>
#include <iostream>
using namespace std;

class NameEmptyException : public exception{
public:
    NameEmptyException() = default;
    ~NameEmptyException() = default;
    // noexcept 是 C++11 引入、放在函数声明上的说明符，
    // 成员函数上用它主要做两件事：1.告知编译器这个函数承诺不会抛出异常，同时影响重载、移动语义、标准库容器行为。
    const char* what() const noexcept override {
        return "姓名为空";
    }
};

class ScoreRangeException : public exception{
public:
    ScoreRangeException() = default;
    ~ScoreRangeException() = default;
    // noexcept 是 C++11 引入、放在函数声明上的说明符，
    // 成员函数上用它主要做两件事：1.告知编译器这个函数承诺不会抛出异常，同时影响重载、移动语义、标准库容器行为。
    const char* what() const noexcept override {
        return "分数不在正常范围内";
    }
};

class Student{
private:
    string name;
    int score;
public:
    Student(string name, int score) : name(name), score(score) {
        if(this->name.empty())
        {
            throw NameEmptyException();
        }
        if(this->score < 0 || this->score > 100)
        {
            throw ScoreRangeException();
        }
    }

    ~Student() = default;

    bool operator>(const Student& other) const
    {
        return this->score > other.score;
    }

    string getName()
    {
        return name;
    }

    int getScore()
    {
        return score;
    }
};

int main()
{
    try{
        Student s1("Tom", 90);
        Student s2("Jerry", 80);
        if(s1 > s2)
        {
            cout << s1.getName() << "的分数" << s1.getScore() << "大于" << s2.getName() << "的分数" << s2.getScore()  << endl;
        }
        else
        {
            cout << s1.getName() << "的分数" << s1.getScore() << "小于等于" << s2.getName() << "的分数" << s2.getScore()  << endl;
        }
    }
    catch(const NameEmptyException& e)
    {
        cout << e.what() << endl;
    }
    catch(const ScoreRangeException& e)
    {
        cout << e.what() << endl;
    }
    catch(...)
    {
        cout << "未知错误" << endl;
    }
}