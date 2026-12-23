// BOJ 30506 - 가위 가위 가위
// 난이도: Silver II
// 푼 날짜: 2023-11-11
// https://www.acmicpc.net/problem/30506

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    // fastio;
    
    int k;
    cin >> k;
    
    string s(100, '2');
    
    string ans(s);
    
    for (int i = 0; i < 100; i++) {
        s[i] = '5';
        
        cout << "? " << s << endl;
        
        int nk;
        cin >> nk;
        
        if (nk > k) {
            ans[i] = '0';
        }
        else if (nk < k) {
            ans[i] = '5';
        }
        else {
            ans[i] = '2';
        }
        
        s[i] = '2';
    }
    
    cout << "! " << ans << endl;
}
