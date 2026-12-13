// BOJ 14464 - 소가 길을 건너간 이유 4
// 난이도: Gold I
// 푼 날짜: 2023-11-14
// https://www.acmicpc.net/problem/14464

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

bool cmp(const pair<int, int> &p1, const pair<int, int> &p2) {
    if (p1.second == p2.second) return p1.first < p2.first;
    return p1.second < p2.second;
}  

int main() {
    fastio;
    
    int c, n;
    cin >> c >> n;
    
    multiset<int> chicken;
    vector<pair<int, int>> cow(n);
    // multiset<pair<int, int>, cmp> cow;
    
    for (int i = 0; i < c; i++) {
        int x;
        cin >> x;
        
        // chicken[i] = x;
        chicken.insert(x);
    }
    
    for (int i = 0; i < n; i++) {
        int u, v;
        cin >> u >> v;
        
        cow[i] = {u, v};
        // cow.insert({u, v});
    }
    
    // sort(chicken.begin(), chicken.end());
    sort(cow.begin(), cow.end(), cmp);
    
    int count = 0;
    
    for (int i = 0; i < n; i++) {
        auto it = chicken.lower_bound(cow[i].first);
        
        if (it != chicken.end() && *it <= cow[i].second) {
            count++;
            chicken.erase(it);
        }
    }
    
    cout << count;
}
