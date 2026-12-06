// BOJ 6595 - 프로거
// 난이도: Gold III
// 푼 날짜: 2023-09-28
// https://www.acmicpc.net/problem/6595

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

double sq(double x) {
    return x * x;
}

double get_dist(pair<double, double> p1, pair<double, double> p2) {
    return sqrt(sq(p1.first - p2.first) + sq(p1.second - p2.second));
}

int main() {
    fastio;
    
    int t = 1;
    
    cout << fixed;
    cout.precision(3);
    
    while (1) {
        int n;
        cin >> n;
        
        if (n == 0) break;
        
        vector<pair<double, double>> stone(n);
        for (int i = 0; i < n; i++) {
            double x, y;
            cin >> x >> y;
            
            stone[i] = make_pair(x, y);
        }
        
        vector<vector<double>> dist(n, vector<double>(n));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                dist[i][j] = get_dist(stone[i], stone[j]);
            }
        }
        
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    dist[i][j] = min(dist[i][j], max(dist[i][k], dist[k][j]));
                }
            }
        }
        
        
        cout << "Scenario #" << t << "\n";
        cout << "Frog Distance = " << dist[0][1] << "\n\n";
        
        t++;
    }
}
