// BOJ 21300 - Bottle Return
// 난이도: Bronze V
// 푼 날짜: 2021-06-20
// https://www.acmicpc.net/problem/21300

#include <iostream>
using namespace std;

int main(void) {
    int sum = 0;
    
    for (int i = 0; i < 6; i++) {
        int a;
        cin >> a;
        sum += a;
    }
    cout << 5 * sum;
    
    return 0;
}
