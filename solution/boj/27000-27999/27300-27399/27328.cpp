// BOJ 27328 - 三方比較 (Three-Way Comparison)
// 난이도: Bronze V
// 푼 날짜: 2024-01-02
// https://www.acmicpc.net/problem/27328

#include <iostream>

int main() {
    int a, b;
    std::cin >> a >> b;
    
    if (a < b) printf("-1");
    else if (a > b) printf("1");
    else printf("0");
    }
