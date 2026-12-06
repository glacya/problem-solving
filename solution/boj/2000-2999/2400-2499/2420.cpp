// BOJ 2420 - 사파리월드
// 난이도: Bronze V
// 푼 날짜: 2021-02-24
// https://www.acmicpc.net/problem/2420

#include <iostream>

using namespace std;

int main(void) {
    long long a, b;
    cin >> a >> b;
    
    if (a > b) cout << a - b;
    else cout << b - a;
    return 0;
}
