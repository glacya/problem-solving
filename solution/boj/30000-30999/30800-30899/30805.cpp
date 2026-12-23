// BOJ 30805 - 사전 순 최대 공통 부분 수열
// 난이도: Gold IV
// 푼 날짜: 2023-11-26
// https://www.acmicpc.net/problem/30805

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<vector<int>> a(101);
    vector<vector<int>> b(101);
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        a[x].push_back(i);
    }
    
    int m;
    cin >> m;
    
    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;
        
        b[x].push_back(i);
    }
    
    int ai = -1;
    int bi = -1;
    vector<int> seq;
    for (int i = 100; i > 0; i--) {
        int ea = 0;
        int eb = 0;
        
        while (ea < a[i].size() && a[i][ea] < ai) {
            ea++;
        }
        
        while (eb < b[i].size() && b[i][eb] < bi) {
            eb++;
        }
        
        while (ea < a[i].size() && eb < b[i].size()) {
            seq.push_back(i);
            
            ai = a[i][ea];
            bi = b[i][eb];
            
            ea++;
            eb++;
        }
    }
    
    cout << seq.size() << "\n";
    for (int x: seq) {
        cout << x << " ";
    }
}
