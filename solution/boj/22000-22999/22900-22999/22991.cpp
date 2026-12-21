// BOJ 22991 - 수요응답형 버스
// 난이도: Platinum V
// 푼 날짜: 2023-12-21
// https://www.acmicpc.net/problem/22991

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
    
    vector<pair<int, int>> requests(n);
    vector<pair<int, int>> bus(m);
    
    for (int i = 0; i < n; i++) {
        int u, v;
        cin >> u >> v;
        
        requests[i] = {u, v};
    }
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        
        bus[i] = {u, v};
    }
    
    auto cs = [](const pair<int, int> &p1, const pair<int, int> &p2) -> bool {
        if (p1.first == p2.first) return p1.second < p2.second;
        return p1.first > p2.first;
    };
    auto ct = [](const pair<int, int> &p1, const pair<int, int> &p2) -> bool {
        if (p1.second == p2.second) return p1.first < p2.first;
        return p1.second > p2.second;
    };
    
    multiset<pair<int, int>, decltype(ct)> entry;
    
    sort(requests.begin(), requests.end(), cs);
    sort(bus.begin(), bus.end(), cs);
    
    // cout << "Sorted requests:\n";
    // for (auto p: requests) {
    //     cout << p.first << ", " << p.second << "\n";
    // }
    
    // cout << "Sorted bus:\n";
    // for (auto p: bus) {
    //     cout << p.first << ", " << p.second << "\n";
    // }
    
    int j = 0;
    int count = 0;
    
    for (int i = 0; i < n; i++) {
        // cout << "Dealing with " << requests[i].first << ", " << requests[i].second << "\n";
        
        while (j < m && requests[i].first <= bus[j].first) {
            // cout << "Adding " << bus[j].first << ", " << bus[j].second << "\n";
            entry.insert(bus[j++]);
        }
        
        auto it = entry.lower_bound(requests[i]);
        
        if (it != entry.end()) {
            entry.erase(it);
            
            // cout << "Found entry.\n";
            count++;
        }
    }
    
    cout << count;
}
