// BOJ 28283 - 해킹
// 난이도: Gold IV
// 푼 날짜: 2023-07-15
// https://www.acmicpc.net/problem/28283

#include <iostream>
#include <vector>
#include <queue>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, M, X, Y;
    cin >> N >> M >> X >> Y;
    
    vector<ll> money(N + 1);
    vector<vector<int>> edge(N + 1);
    vector<bool> visited(N + 1);
    
    for (int i = 1; i <= N; i++) {
        cin >> money[i];
    }
    
    for (int i = 0; i < M; i++) {
        int s, e;
        cin >> s >> e;
        
        edge[s].push_back(e);
        edge[e].push_back(s);
    }
    
    queue<pair<int, ll>> q;
    for (int i = 0; i < Y; i++) {
        int b;
        cin >> b;
        q.push(make_pair(b, 0));
        visited[b] = true;
    }
    
    priority_queue<ll> pq;
    
    while (!q.empty()) {
        auto t = q.front();
        q.pop();
        
        int vertex = t.first;
        ll level = t.second;
        
        if (level > 0) {
            pq.push(level * money[vertex]);
        }
        
        for (int next: edge[vertex]) {
            if (!visited[next]) {
                visited[next] = true;
                q.push(make_pair(next, level + 1));
            }
        }
    }
    
    if (pq.size() != N) {
        for (int i = 1; i <= N; i++) {
            if (!visited[i] && (money[i] > 0)) {
                cout << -1;
                return 0;
            }
        }
    }

    ll total = 0;
    
    while (X--) {
        if (pq.empty()) {
            break;
        }
        total += pq.top();
        pq.pop();
    }
    
    cout << total;

    return 0;
}
