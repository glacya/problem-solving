// BOJ 29442 - Physical Education
// 난이도: Gold II
// 푼 날짜: 2023-10-21
// https://www.acmicpc.net/problem/29442

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<pair<int, int>> oddity_even;
    vector<pair<int, int>> oddity_odd;
    
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        
        int odd = 0;
        int even = 0;
        int size = s.size();
        
        for (int j = 0; j < size; j++) {
            if (s[j] == 'B') {
                if (j % 2) even++;
                else odd++;
            }
        }
        
        if (size % 2) {
            oddity_odd.push_back({odd, even});
        }
        else {
            oddity_even.push_back({odd, even});
        }
    }
    
    if (oddity_odd.empty()) {
        int ans = 0;
        for (auto p: oddity_even) {
            ans += p.first;
        }
        cout << ans;
    }
    else {
        int os = oddity_odd.size();
        auto cmp = [](const pair<int, int> &p1, const pair<int, int> &p2) -> bool {return p1.second - p1.first < p2.second - p2.first;};
        sort(oddity_odd.begin(), oddity_odd.end(), cmp);
        
        int ans = 0;
        for (int i = 0; i < os; i++) {
            if (i < (os + 1) / 2) {
                ans += oddity_odd[i].first;
            }
            else {
                ans += oddity_odd[i].second;
            }
        }
        
        for (auto p: oddity_even) {
            ans += max(p.first, p.second);
        }
        
        cout << ans;
    }
}
