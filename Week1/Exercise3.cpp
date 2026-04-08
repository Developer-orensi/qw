/*
# Exercise 3
1. v를 순회하며 모든 요소 출력하기
2. m을 순회하며 모든 키-값 쌍을 출력하기
*/

#include <iostream>
#include <vector>
#include <map>
using namespace std;

int main(void) {
    std::vector<int> v = { 1, 2, 3, 4, 5 };
    std::map<std::string, int> m = {
        { "John", 20 },
        { "Jane", 30 },
        { "Bob", 40 }
    };

    // TODO
    for (auto& e : v) cout << e << ' ';
    cout << '\n';

    for (auto& [k, v] : m) cout << k << ':' << v << ' ';
    cout << '\n';

    return 0;
}