// BOJ 29155 - 개발자 지망생 구름이의 취업 뽀개기
// 난이도: Silver III
// 푼 날짜: 2023-09-02
// https://www.acmicpc.net/problem/29155

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1000000007;


int main() {
    int n;
    cin >> n;
    
    int p[5];
    for (int i = 0; i < 5; i++) {
        cin >> p[i];
    }
    
    vector<vector<int>> problems(5);
    
    for (int i = 0; i < n; i++) {
        int k, t;
        cin >> k >> t;
        
        problems[k - 1].push_back(t);
    }
    
    int total = 240;
    for (int i = 0; i < 5; i++) {
        sort(problems[i].begin(), problems[i].end());
        
        int base = problems[i][p[i] - 1] - problems[i][0];
        for (int j = 0; j < p[i]; j++) {
            base += problems[i][j];
        }
        
        total += base;
    }
    
    cout << total;
}
