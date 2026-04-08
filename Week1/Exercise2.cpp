/*
# Exercise 2
- 각자 자신의 클래스 이름을 출력하도록 아래 코드를 수정하기
*/

#include <iostream>

using namespace std;

class Base {
public:
    Base() = default;

    void whatIsMyClass() {
        cout << "MyClass is Base" << endl;
    }
};

class A {
public:
    A() = default;
};

class B {
public:
    B() = default;
};

int main(void) {
    Base* b1 = new A();
    Base* b2 = new B();

    b1->whatIsMyClass(); // "MyClass is A"
    b2->whatIsMyClass(); // "MyClass is B"

    delete b1;
    delete b2;

    return 0;
}