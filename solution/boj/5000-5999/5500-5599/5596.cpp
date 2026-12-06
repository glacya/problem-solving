// BOJ 5596 - 시험 점수
// 난이도: Bronze IV
// 푼 날짜: 2021-02-26
// https://www.acmicpc.net/problem/5596

#include <iostream>

using namespace std;

int main(void) {
    int a, b, c, d, sum;
    cin >> a >> b >> c >> d;
    sum = a + b + c + d;
    
    cin >> a >> b >> c >> d;
    
    if (sum > a + b + c + d) cout << sum;
    else cout << a + b + c + d;
}
