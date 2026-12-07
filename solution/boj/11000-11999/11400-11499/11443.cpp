// BOJ 11443 - 짝수번째 피보나치 수의 합
// 난이도: Gold II
// 푼 날짜: 2023-10-11
// https://www.acmicpc.net/problem/11443

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

constexpr ll mod = 1e9 + 7;

vector<vector<ll>> mul(vector<vector<ll>> &m1, vector<vector<ll>> &m2) {
    vector<vector<ll>> ans(2, vector<ll>(2));
    
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                ans[i][j] += m1[i][k] * m2[k][j];
                ans[i][j] %= mod;
            }
        }
    }
    return ans;
}

int main() {
    fastio;
    
    ll n;
    cin >> n;
    
    vector<vector<ll>> m = {{1, 0}, {0, 1}};
    vector<vector<ll>> f = {{0, 1}, {1, 1}};
    
    if (n % 2) n--;
    
    while (n) {
        if (n % 2) {
            m = mul(m, f);
        }
        f = mul(f, f);
        n /= 2;
    }
    
    cout << (m[1][1] + mod - 1) % mod;
}
