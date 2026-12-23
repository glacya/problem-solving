// BOJ 30866 - NOT a SAT problem
// 난이도: Silver II
// 푼 날짜: 2023-12-03
// https://www.acmicpc.net/problem/30866

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    for (int i = 0; i < m; i++) {
        int c;
        cin >> c;
        
        set<int> nums;
        bool always = false;
        for (int j = 0; j < c; j++) {
            int x;
            cin >> x;
            
            if (nums.find(-x) != nums.end()) {
                always = true;
            }
            
            nums.insert(x);
        }
        
        if (!always) {
            cout << "YES\n";
            for (int i = 1; i <= n; i++) {
                if (nums.find(i) != nums.end()) {
                    cout << "0 ";
                }
                else cout << "1 ";
            }
            
            return 0;
        }
    }
    
    cout << "NO";
}
