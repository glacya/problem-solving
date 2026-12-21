// BOJ 29753 - 최소 성적
// 난이도: Silver IV
// 푼 날짜: 2023-09-16
// https://www.acmicpc.net/problem/29753

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define int long long

using namespace std;
typedef long long ll;

double fx(double x) {
    return floor(x * 100.0) / 100.0;
}


int32_t main() {
    fastio;
    
    map<string, int> cmap = {{"A+", 9}, {"A0", 8}, {"B+", 7}, {"B0", 6}, {"C+", 5}, {"C0", 4}, {"D+", 3}, {"D0", 2}, {"F", 0}};
    map<int, string> rmap;
    for (auto p: cmap) {
        rmap[p.second] = p.first;
    }
    
    int n;
    double r;
    cin >> n >> r;
    
    int tr = floor(r * 100.0 + 0.5);
    
    int cs = 0;
    int cr = 0;
    for (int i = 1; i < n; i++) {
        int x;
        string s;
        cin >> x >> s;
        
        cs += x;
        cr += x * cmap[s];
    }
    int x;
    cin >> x;
    cs += x;
    
    cr *= 100;
    x *= 100;
    
    // cout << x << " ";
    // cout << cr << " " << cs << " " << tr << "\n";
    if (cr / (2 * cs) > tr) {
        cout << "F";
        return 0;
    }
    
    for (int i = 2; i <= 9; i++) {
        // cout << (cr + i * x) / (2 * cs) << " " << tr << "\n";
        if ((cr + i * x) / (2 * cs) > tr) {
            cout << rmap[i];
            return 0;
        }
    }
    
    cout << "impossible";
    return 0;
}
