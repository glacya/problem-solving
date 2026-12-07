// BOJ 10266 - 시계 사진들
// 난이도: Platinum IV
// 푼 날짜: 2023-11-29
// https://www.acmicpc.net/problem/10266

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    bitset<720000> s;
    bitset<360000> p;
    
    int n;
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        s.set(x);
        s.set(x + 360000);
    }
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        p.set(x);
    }
    
    vector<int> fail(360000);
    
    for (int i = 1, j = 0; i < 360000; i++) {
        while (j > 0 && p[i] != p[j]) {
            j = fail[j - 1];
        }
        
        if (p[i] == p[j]) {
            fail[i] = ++j;
        }
    }
    
    for (int i = 0, j = 0; i < 720000; i++) {
        while (j > 0 && s[i] != p[j]) {
            j = fail[j - 1];
        }
        
        if (s[i] == p[j]) {
            j++;
            
            if (j == 360000) {
                cout << "possible";
                return 0;
            }
        }
    }
    
    cout << "impossible";
}
