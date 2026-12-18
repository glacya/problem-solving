// BOJ 16991 - 외판원 순회 3
// 난이도: Gold I
// 푼 날짜: 2023-08-31
// https://www.acmicpc.net/problem/16991

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr double X = 1e8;

vector<vector<double>> edges;
vector<vector<double>> dp;

void dfs(int vertex, int visited, int n) {
    if (dp[vertex][visited] != -1.0) {
        return;
    }
    
    if (visited == ((1 << n) - 1)) {
        dp[vertex][visited] = edges[vertex][0];
        return;
    }
    

    bool no_further = true;
    int bm = 1;    
    for (int i = 0; i < n; i++) {
        if (!(visited & bm)) {
            no_further = false;
            dfs(i, visited | bm, n);
            
            if (dp[vertex][visited] == -1.0)
                dp[vertex][visited] = dp[i][visited | bm] + edges[vertex][i];
            else
                dp[vertex][visited] = min(dp[vertex][visited], dp[i][visited | bm] + edges[vertex][i]);
        }
        bm <<= 1;
    }
    
    if (no_further) {
        dp[vertex][visited] = X;
    }
}

double sq(double x) {
    return x * x;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    edges = vector<vector<double>>(n, vector<double>(n));
    dp = vector<vector<double>>(n, vector<double>(1 << n, -1));
    vector<vector<double>> pos(n, vector<double>(2));
    
    for (int i = 0; i < n; i++) {
        cin >> pos[i][0] >> pos[i][1];
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            edges[i][j] = sqrt(sq(pos[i][0] - pos[j][0]) + sq(pos[i][1] - pos[j][1]));
        }
    }
    
    dfs(0, 1, n);
    cout << fixed;
    cout.precision(10);
    cout << dp[0][1];
    
    return 0;
}
