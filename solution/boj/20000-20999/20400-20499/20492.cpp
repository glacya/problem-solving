// BOJ 20492 - 세금
// 난이도: Bronze V
// 푼 날짜: 2021-02-20
// https://www.acmicpc.net/problem/20492

#include <iostream>
using namespace std;

int main(void) {
    int a;
    cin >> a;
    cout << a / 1000 * 780 << " " << a / 1000 * 956;
}
