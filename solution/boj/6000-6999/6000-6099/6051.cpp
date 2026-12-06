// BOJ 6051 - 시간 여행
// 난이도: Gold II
// 푼 날짜: 2023-10-25
// https://www.acmicpc.net/problem/6051

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<pair<char, int>> query(n + 1, {'a', -1});
    vector<int> result(n + 1, -1);
    
    for (int i = 1; i <= n; i++) {
        char c;
        cin >> c;
        
        if (c != 's') {
            int x;
            cin >> x;
            
            query[i] = {c, x};
        }
        else {
            query[i] = {c, -1};
        }
    }
    
    vector<int> qi(n + 1);
    vector<int> prev(n + 1);
    for (int i = 1; i <= n; i++) {
        switch (query[i].first) {
            case 'a': {
                qi[i] = i;
                prev[i] = qi[i - 1];
                break;
            }
            case 's': {
                qi[i] = prev[i - 1];
                prev[i] = prev[prev[i - 1]];
                break;
            }
            case 't': {
                int v = query[i].second - 1;
                qi[i] = qi[v];
                prev[i] = prev[qi[v]];
                
                break;
            }
        }
        
        // cout << "Query #" << i << ": qi = " << qi[i] << ", prev = " << prev[i] << ", result = ";
        // cout << "Query #" << i << ": " << query[i].first << "\t" << query[i].second << "\tUsing index " << qi[i] << ": ";
        cout << query[qi[i]].second << "\n";
    }
}
