// BOJ 30463 - K-문자열
// 난이도: Gold III
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/30463

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Node {
public:
    int v;
    int sw;
    int dist;
    
    Node() {}
    Node(int v, int s, int d) {
        this->v = v;
        this->sw = s;
        this->dist = d;
    }
};

int main() {
    fastio;
    
    int n, k;
    cin >> n >> k;
    
    vector<ll> freqs(1024);
    
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        
        int bm = 0;
        for (int j = 0; j < 10; j++) {
            bm |= (1 << (s[j] - '0'));
        }
        freqs[bm]++;
    }
    
    ll pairs = 0;
    for (int i = 0; i < 1024; i++) {
        for (int j = 0; j < 1024; j++) {
            if (i == j) {
                if (__builtin_popcount(i) == k) {
                    pairs += (freqs[i] - 1) * freqs[i];
                }
            }
            else {
                if (__builtin_popcount(i | j) == k) {
                    pairs += freqs[i] * freqs[j];
                }
            }
        }
    }
    cout << pairs / 2;
}
