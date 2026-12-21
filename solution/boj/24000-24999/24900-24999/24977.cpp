// BOJ 24977 - Visits
// 난이도: Gold II
// 푼 날짜: 2023-10-17
// https://www.acmicpc.net/problem/24977

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> next(n + 1);
    vector<ll> moo(n + 1);
    vector<int> visited(n + 1);
    
    for (int i = 1; i <= n; i++)
        cin >> next[i] >> moo[i];
    
    ll total = 0;
    for (int i = 1; i <= n; i++) {
        if (visited[i] == 0) {
            int v = i;
            ll moo_sum = 0;
            while (1) {
                if (visited[v] == 1) {
                    int u = v;
                    ll min_moo = 1e18;
                    do {
                        visited[u] = 2;
                        min_moo = min(min_moo, moo[u]);
                        u = next[u];
                    } while (u != v);
                    
                    u = i;
                    while (u != v) {
                        visited[u] = 2;
                        u = next[u];
                    }
                    
                    total += moo_sum - min_moo;
                    break;
                }
                else if (visited[v] == 2) {
                    int u = i;
                    while (u != v) {
                        visited[u] = 2;
                        u = next[u];
                    }
                    
                    total += moo_sum;
                    break;
                }
                
                visited[v] = 1;
                moo_sum += moo[v];
                v = next[v];
            }
        }
    }
    cout << total;
}
