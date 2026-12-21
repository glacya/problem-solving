// BOJ 28444 - HI-ARC=?
// 난이도: Bronze V
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28444

#include <iostream>
#include <vector>
#include <string>

using namespace std;
typedef long long ll;

int main() {
    int h, i, a, r, c;
    cin >> h >> i >> a >> r >> c;
    
    cout << h * i - a * r * c;

    return 0;
}
