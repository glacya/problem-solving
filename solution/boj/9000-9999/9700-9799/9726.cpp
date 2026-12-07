// BOJ 9726 - Negative Binary
// 난이도: Gold III
// 푼 날짜: 2023-06-28
// https://www.acmicpc.net/problem/9726

#include <iostream>
#include <vector>
#include <string>

using namespace std;
typedef long long ll;
typedef unsigned long long ull;

string utos(ull u) {
    string s = "";
    while (u) {
        if (u % 2) {
            s = "1" + s;
        }
        else {
            s = "0" + s;
        }
        u /= 2;
    }
    if (s == "") s = "0";
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin >> t;
    
    for (int z = 1; z <= t; z++) {
        ull ans = 0;
        ll value;
        cin >> value;
        
        bool pos = value > 0;
        while (value != 0) {
            if (pos) {
                ull bits = 1;
                ll x = 1;
                ll left = 1;
                ll right = 1;
                
                while (!(value >= left && value <= right)) {
                    x *= 4;
                    bits <<= 2;
                    left = right + 1;
                    right = right + x;
                    // cout << left << " " << right << "\n";
                }
                value -= x;
                ans += bits;
            }
            else {
                ull bits = 2;
                ll x = -2;
                ll left = -2;
                ll right = -1;
                
                while (value < left || value > right) {
                    x *= 4;
                    bits <<= 2;
                    right = left - 1;
                    left = left + x;
                }
                value -= x;
                ans += bits;
            }
            // cout << value << "\n";
            pos = value > 0;
        }
        
        cout << "Case #" << z << ": " << utos(ans) << "\n";
    }

    return 0;
}
