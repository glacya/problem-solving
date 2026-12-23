// BOJ 30458 - 팰린드롬 애너그램
// 난이도: Silver IV
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/30458

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    string s;
    cin >> s;
    
    vector<int> freq(26);
    
    for (int i = 0; i < n; i++) {
        if (i * 2 + 1 == n) continue;
        
        freq[(int) (s[i] - 'a')]++;
    }
    
    for (int i = 0; i < 26; i++){
        if (freq[i] % 2) {
            cout << "No";
            return 0;
        }
    }
    
    cout << "Yes";
}
