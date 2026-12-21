// BOJ 28293 - 자릿수
// 난이도: Silver I
// 푼 날짜: 2023-08-14
// https://www.acmicpc.net/problem/28293

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
#include <cmath>
#include <unordered_map>

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    double a, b;
    cin >> a >> b;
    
    cout << (int) floor(b * log10(a)) + 1;
    
    return 0;
}
