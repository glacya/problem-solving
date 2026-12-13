// BOJ 12904 - A와 B
// 난이도: Gold V
// 푼 날짜: 2023-09-23
// https://www.acmicpc.net/problem/12904

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    string s;
    string t;
    cin >> s >> t;
    
    int sn = s.size();
    int left = 0;
    int right = t.size() - 1;
    bool rev = false;
    
    while (right - left + 1 > sn) {
        if (rev) {
            if (t[left] == 'A') {
                left++;
            }
            else if (t[left] == 'B') {
                left++;
                rev = !rev;
            }
            else break;
        }
        else {
            if (t[right] == 'A') {
                right--;
            }
            else if (t[right] == 'B') {
                right--;
                rev = !rev;
            }
            else break;
        }
    }
    
    string sub = t.substr(left, right - left + 1);
    
    if (rev) reverse(sub.begin(), sub.end());
    
    cout << (sub == s);
    
    return 0;
}
