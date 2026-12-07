// BOJ 8410 - Meeting
// 난이도: Gold II
// 푼 날짜: 2024-01-17
// https://www.acmicpc.net/problem/8410

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

vector<vector<int>> mul(vector<vector<int>> &v1, vector<vector<int>> &v2) {
    vector<vector<int>> v(2, vector<int>(2));
    
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                v[i][j] += v1[i][k] * v2[k][j];
                v[i][j] %= 10;
            }
        }
    }
    
    return v;
}

int power(int n) {
    vector<vector<int>> iden = {{1, 0}, {0, 1}};
    vector<vector<int>> fib = {{1, 1}, {1, 0}};
    
    while (n) {
        if (n % 2) iden = mul(iden, fib);
        fib = mul(fib, fib);
        
        n /= 2;
    }
    
    return iden[0][0];
}

int main() {
    fastio;
    
    int n;
    cin >> n;

    cout << (power(n) + power(n - 2)) % 10;
}
