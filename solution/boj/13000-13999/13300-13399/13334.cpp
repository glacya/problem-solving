// BOJ 13334 - 철로
// 난이도: Gold II
// 푼 날짜: 2023-06-17
// https://www.acmicpc.net/problem/13334

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool c1(const pair<int, int> &p1, const pair<int, int> &p2) {
    if (p1.first == p2.first) return p1.second < p2.second;
    return p1.first < p2.first;
}

bool c2(const pair<int, int> &p1, const pair<int, int> &p2) {
    if (p1.second == p2.second) return p1.first > p2.first;
    return p1.second > p2.second;
}

bool cx2(const pair<int, int> &p1, const pair<int, int> &p2) {
    return p1.second > p2.second;
}

bool cx1(const pair<int, int> &p1, const pair<int, int> &p2) {
    return p1.first < p2.first;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    vector<pair<int, int>> rc(n);
    int d;
    
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        rc[i] = make_pair(min(x, y), max(x, y));
    }
    cin >> d;
    
    vector<pair<int, int>> r1;
    
    for (int i = 0; i < n; i++) {
        if (rc[i].second - rc[i].first <= d) {
            r1.push_back(rc[i]);
        }
    }
    n = r1.size();
    
    vector<pair<int, int>> r2(r1);
    
    sort(r1.begin(), r1.end(), c1);
    sort(r2.begin(), r2.end(), c2);
    
    int max_count = 0;
    
    int prev_f = 0x7fffffff;
    for (int i = 0; i < n; i++) {
        if (r1[i].first + d > r2.front().second) break;
        if (r1[i].first == prev_f) continue;
        
        auto it = lower_bound(r2.begin(), r2.end(), make_pair(r1[i].first, r1[i].first + d), cx2);
        
        int removed = distance(r2.begin(), it);
        max_count = max(max_count, n - i - removed);
        
        prev_f = r1[i].first;
    }
    
    int prev_s = 0x7fffffff;
    for (int i = 0; i < n; i++) {
        if (r2[i].second - d < r1.front().first) break;
        if (prev_s == r2[i].second) continue;
        
        auto it = lower_bound(r1.begin(), r1.end(), make_pair(r2[i].second - d, r2[i].second), cx1);

        int removed = distance(r1.begin(), it);
        max_count = max(max_count, n - i - removed);
        
        prev_s = r2[i].second;
    }
    
    cout << max_count;
    
    return 0;
}
