// BOJ 30457 - 단체줄넘기
// 난이도: Silver V
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/30457

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    vector<int> freq(1001);
    
    int n;
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        freq[x]++;
    }
    
    int total = 0;
    for (int i = 1; i <= 1000; i++) {
        total += min(freq[i], 2);
    }
    
    cout << total;
}
