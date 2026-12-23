// BOJ 30108 - 교육적인 트리 문제
// 난이도: Gold IV
// 푼 날짜: 2023-09-30
// https://www.acmicpc.net/problem/30108

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<vector<int>> edges(n + 1);
    vector<ll> value(n + 1);
    
    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        
        edges[p].push_back(i);
    }
    
    for (int i = 1; i <= n; i++) {
        cin >> value[i];
    }
    
    priority_queue<pair<ll, int>> pq;
    pq.push(make_pair(value[1], 1));
    
    ll weight_total = 0;
    for (int i = 1; i <= n; i++) {
        pair<ll, int> p = pq.top();
        pq.pop();
        
        weight_total += p.first;
        cout << weight_total << "\n";
        
        for (int c: edges[p.second]) {
            pq.push(make_pair(value[c], c));
        }
    }
}
