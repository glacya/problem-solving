// BOJ 13701 - 중복 제거
// 난이도: Gold IV
// 푼 날짜: 2023-09-28
// https://www.acmicpc.net/problem/13701

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    vector<unsigned int> bitset(1 << 20);
    
    while (!cin.eof()) {
        int x;
        cin >> x;
        
        unsigned int v = (1u << (x % 32));
        if (!(bitset[x / 32] & v)) {
            bitset[x / 32] |= v;
            cout << x << " ";
        }
    }
}
