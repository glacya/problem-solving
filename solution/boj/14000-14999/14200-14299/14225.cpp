// BOJ 14225 - 부분수열의 합
// 난이도: Silver I
// 푼 날짜: 2023-12-08
// https://www.acmicpc.net/problem/14225

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> arr(n);
    set<int> s;
    
    for (int i = 0; i < n; i++) cin >> arr[i];
    
    for (int i = 0; i < (1 << n); i++) {
        int v = 0;
        for (int j = 0; j < n; j++) {
            if (i & (1 << j)) v += arr[j];
        }
        
        s.insert(v);
    }
    
    int t = 0;
    for (int x: s) {
        if (x != t) {
            cout << t;
            return 0;
        }
        t++;
    }
    
    cout << *s.rbegin() + 1;
}
