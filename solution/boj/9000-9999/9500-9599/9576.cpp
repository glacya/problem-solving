// BOJ 9576 - 책 나눠주기
// 난이도: Gold II
// 푼 날짜: 2023-12-21
// https://www.acmicpc.net/problem/9576

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

vector<int> student;
vector<int> book;
vector<vector<int>> edges;
vector<bool> visited;

bool bm_dfs(int v) {
    visited[v] = true;
    for (int c: edges[v]) {
        if (!visited[book[c]] && (book[c] == 0 || bm_dfs(book[c]))) {
            book[c] = v;
            student[v] = c;
            return true;
        }
    }
    
    return false;
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int n, m;
        cin >> n >> m;
        
        student = vector<int>(m + 1);
        book = vector<int>(n + 1);
        edges = vector<vector<int>>(m + 1);
        
        for (int i = 1; i <= m; i++) {
            int a, b;
            cin >> a >> b;
            
            for (int j = a; j <= b; j++) {
                edges[i].push_back(j);
            }
        }
        
        for (int i = 1; i <= m; i++) {
            visited = vector<bool>(m + 1);
            
            if (student[i] == 0)
                bm_dfs(i);
        }
        
        int count = 0;
        for (int i = 1; i <= m; i++) {
            if (student[i]) count++;
        }
        cout << count << "\n";
    }
}
