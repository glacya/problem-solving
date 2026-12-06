// BOJ 4666 - Exchange Rates
// 난이도: Gold I
// 푼 날짜: 2024-01-14
// https://www.acmicpc.net/problem/4666

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

ll gcd(ll x, ll y) {
    if (x < y) swap(x, y);
    
    if (y == 0) return x;
    if (y == 1) return 1;
    if (x == y) return x;
    
    return gcd(y, x % y);
}

map<string, int> item_id;
vector<bool> visited(60);
vector<vector<pair<int, pair<ll, ll>>>> edges(60);

pair<ll, ll> dfs(int v, int target, pair<ll, ll> prev) {
    if (v == target) {
        return prev;
    }
    
    visited[v] = true;
    
    for (auto [c, p]: edges[v]) {
        if (!visited[c]) {
            pair<ll, ll> next = {prev.first * p.first, prev.second * p.second};
            ll g = gcd(next.first, next.second);
            
            next.first /= g;
            next.second /= g;
            
            pair<ll, ll> query = dfs(c, target, next);
            
            if (query.first > 0) {
                return query;
            }
        }
    }
    
    return make_pair(-1, -1);
}

int main() {
    fastio;
    
    int id = 0;
    
    while (1) {
        char qt, eq;
        cin >> qt;
        
        if (qt == '.') break;
        else if (qt == '?') {
            string i1, i2;
            cin >> i1 >> eq >> i2;
            
            visited = vector<bool>(60);
            pair<ll, ll> query = dfs(item_id[i1], item_id[i2], make_pair(1, 1));
            
            if (query.first < 0) {
                cout << "? " << i1 << " = ? " << i2 << "\n";
            }
            else {
                ll g = gcd(query.first, query.second);
                cout << query.first / g << " " << i1 << " = " << query.second / g << " " << i2 << "\n";
            }
        }
        else {
            ll left, right;
            string i1, i2;
            cin >> left >> i1 >> eq >> right >> i2;
            
            if (item_id.find(i1) == item_id.end()) {
                item_id[i1] = id++;
            }
            
            if (item_id.find(i2) == item_id.end()) {
                item_id[i2] = id++;
            }
            
            edges[item_id[i1]].push_back(make_pair(item_id[i2], make_pair(left, right)));
            edges[item_id[i2]].push_back(make_pair(item_id[i1], make_pair(right, left)));
        }
    }
}
