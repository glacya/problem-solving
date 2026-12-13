// BOJ 13873 - Hotel Rewards
// 난이도: Platinum V
// 푼 날짜: 2023-10-25
// https://www.acmicpc.net/problem/13873

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> parent;

int find(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find(parent[v]);
}

void unite(int v1, int v2) {
    int p1 = find(v1);
    int p2 = find(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    parent[p2] = p1;
}

int main() {
    fastio;
    
    int n, k;
    cin >> n >> k;
    
    int total_cost = 0;
    vector<int> cost(n);
    parent = vector<int>(n + 1);
    
    priority_queue<pair<int, int>> pq;
    
    for (int i = 0; i <= n; i++) {
        parent[i] = i;
    }
    
    for (int i = 0; i < n; i++) {
        cin >> cost[i];
        
        total_cost += cost[i];
        
        if (i >= k) {
            int segdex = (i - k) / (k + 1) + 1;
            
            // cout << "Pushed " << cost[i] << ", " << segdex << " to PQ\n";
            
            pq.push({cost[i], segdex});
        }
    }
    
    if (n <= k) {
        cout << total_cost;
        return 0;
    }
    
    int segments = (n - k - 1) / (k + 1) + 1;
    
    while (segments > 0) {
        assert(!pq.empty());
        pair<int, int> entry = pq.top();
        pq.pop();
        
        int c = entry.first;
        int segdex = entry.second;
        
        int p = find(segdex);
        
        if (p > 0) {
            total_cost -= c;
            segments--;
            unite(p - 1, p);
        }
    }
    
    cout << total_cost;
}
