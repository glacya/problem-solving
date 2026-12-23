// BOJ 30619 - 내 집 마련하기
// 난이도: Silver II
// 푼 날짜: 2023-11-12
// https://www.acmicpc.net/problem/30619

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> a(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    
    int m;
    cin >> m;
    
    while (m--) {
        int l, r;
        cin >> l >> r;
        
        vector<int> ori_a(a);
        vector<int> b(r - l + 1);
        
        int index = 0;
        for (int i = 1; i <= n; i++) {
            if (a[i] >= l && a[i] <= r) {
                b[index++] = a[i];
            }
        }
        
        sort(b.begin(), b.end());
        
        index = 0;
        
        for (int i = 1; i <= n; i++) {
            if (a[i] >= l && a[i] <= r) {
                cout << b[index++] << " ";
            }
            else {
                cout << a[i] << " ";
            }
        }
        cout << "\n";
    }
}
