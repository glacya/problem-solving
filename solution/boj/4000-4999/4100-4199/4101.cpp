// BOJ 4101 - 크냐?
// 난이도: Bronze V
// 푼 날짜: 2023-09-10
// https://www.acmicpc.net/problem/4101

#include <iostream>
using namespace std;

int main() {
    while (1) {
        int a, b;
        cin >> a >> b;
        
        if (a == 0 && b == 0) return 0;
        if (a > b) cout << "Yes\n";
        else cout << "No\n";
    }
}
