// BOJ 27452 - (재밌고 웃기고 센스있고 깔끔한 제목)
// 난이도: Platinum V
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/27452

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    vector<ll> seq(89);
    seq[0] = 2;
    seq[1] = 2;
    
    for (int i = 2; i < 89; i++) {
        seq[i] = seq[i - 1] + seq[i - 2] + 2;
        // cout << seq[i] << "\n";
    }
    
    // cout << seq[85] << ", " << seq[86] << "\n";
    
    while (t--) {
        ll n, k;
        cin >> n >> k;
        
        if (n <= 89) {
            if (seq[n - 1] < k) {
                cout << "0\n";
                continue;
            }
                
            ll num = n - 1;
            ll index = k;
            
            while (index > 1 && index < seq[num]) {
                ll left = seq[num - 2];
                
                if (index <= left + 1) {
                    num = num - 2;
                    index--;
                }
                else {
                    num = num - 1;
                    index -= (left + 1);
                }
            }
            
            cout << (index == 1 ? "(\n" : ")\n");
        }
        else {
            if (n / 2 >= k) {
                cout << "(\n";
                continue;
            }
            
            ll depths = (n - 88) / 2;
            ll num = n - depths * 2 - 1;
            ll index = k - depths;
            
            // cout << depths << ", " << num << ", " << index << "\n";
            
            while (index > 1 && (index < seq[num])) {
                ll left = seq[num - 2];
                
                if (index <= left + 1) {
                    num = num - 2;
                    index--;
                }
                else {
                    num = num - 1;
                    index -= (left + 1);
                }
            }
            
            cout << (index == 1 ? "(\n" : ")\n");
        }
    }
}
