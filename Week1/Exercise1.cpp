/*
# Exercise 1
- 출력 결과는 20이어야 한다
- 메모리 누수가 없어야 한다
- reference를 사용해야 한다
*/

#include <iostream>
using namespace std;

void setValue(____ a) {
    a = 20;
}

int main(void) {
    int* p = new int(10);

    setValue(____);

    cout << *p << endl;

    ____ p;

    return 0;
}