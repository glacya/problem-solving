// BOJ 29702 - 이상한 호텔의 송이
// 난이도: Silver III
// 푼 날짜: 2023-09-09
// https://www.acmicpc.net/problem/29702

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

string get_name(int d, ll num) {
    string ds = to_string(d);
    string ns = to_string(num);
    
    if (ns.size() < 18) {
        ns = string(18 - ns.size(), '0') + ns;
    }
    return ds + ns;
}

int main() {
    fastio;
    int t;
    cin >> t;
    
    while (t--) {
        ll n;
        cin >> n;
        
        int depth = 0;
        for (int i = 1; i <= 60; i++) {
            if (n < (1LL << i)) {
                depth = i;
                break;
            }
        }
        
        // cout << "Depth = " << depth << "\n";
        
        ll p2 = (1LL << (depth - 1));
        while (depth > 0) {
            cout << get_name(depth, n - p2 + 1) << "\n";
            
            depth--;
            p2 /= 2;
            n /= 2;
        }
    }
}
