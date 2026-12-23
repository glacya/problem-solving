// BOJ 30502 - 미역은 식물 아닌데요
// 난이도: Bronze I
// 푼 날짜: 2023-11-11
// https://www.acmicpc.net/problem/30502

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<int> photo(n + 1, 2);
    vector<int> kinetic(n + 1, 2);
    
    for (int i = 0; i < m; i++) {
        int x, v;
        char c;
        
        cin >> x >> c >> v;
        
        if (c == 'P') {
            photo[x] = v;
        }
        else {
            kinetic[x] = v;
        }
    }
    
    int candi = 0;
    int ok = 0;
    for (int i = 1; i <= n; i++) {
        if (photo[i] == 1 && kinetic[i] == 0) {
            ok++;
        }
        else if (photo[i] != 0 && kinetic[i] != 1) {
            candi++;
        }
    }
    cout << ok << " " << ok + candi;
}
