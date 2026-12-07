// BOJ 7983 - 내일 할거야
// 난이도: Gold V
// 푼 날짜: 2023-09-23
// https://www.acmicpc.net/problem/7983

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

bool cmp_deadline(const pair<int, int> &p1, const pair<int, int> &p2) {
    return p1.second > p2.second;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    // {과제 하는데 걸리는 시간, 과제 제출 기한}
    vector<pair<int, int>> hw(n);
    
    for (int i = 0; i < n; i++) {
        int d, t;
        cin >> d >> t;
        
        hw[i] = make_pair(d, t);
    }
    
    sort(hw.begin(), hw.end(), cmp_deadline);
    
    int start_time = hw[0].second;
    
    for (int i = 0; i < n; i++) {
        start_time = min(start_time, hw[i].second);
        start_time -= hw[i].first;
    }
    
    cout << start_time;
    
    return 0;
}
