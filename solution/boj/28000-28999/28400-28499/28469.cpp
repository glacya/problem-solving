// BOJ 28469 - Equilibrium Points
// 난이도: Gold I
// 푼 날짜: 2023-08-23
// https://www.acmicpc.net/problem/28469

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

double get_force(vector<double> &pos, vector<double> &charge, double x, double p1) {
    int n = pos.size();
    
    double force = 0.0;
    for (int i = 0; i < n; i++) {
        double dist = x - pos[i];
        double fi = charge[i] / (dist * dist);
        
        if (pos[i] == p1) {
            force -= fi;
        }
        else {
            force += fi;
        }
    }
    
    return force;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N;
    cin >> N;
    
    vector<double> pos(N);
    
    double p1 = 1e18;
    double p2 = 1e18;
    
    for (int i = 0; i < N; i++) {
        cin >> pos[i];
        
        if (pos[i] < p1) {
            p2 = p1;
            p1 = pos[i];
        }
        else if (pos[i] < p2) {
            p2 = pos[i];
        }
    }
    
    vector<double> charge(N);
    
    for (int i = 0; i < N; i++) {
        cin >> charge[i];
    }
    
    double left = p1;
    double right = p2;
    double mid = (left + right) / 2.0;
    
    while (1) {
        double prev_mid = mid;
        double mf = get_force(pos, charge, mid, p1);
        
        if (mf > 0.0) {
            right = mid;
            mid = (left + right) / 2;
        }
        else if (mf < 0.0) {
            left = mid;
            mid = (left + right) / 2;
        }
        else break;
        
        if (abs(prev_mid - mid) <= 1e-7) {
            break;
        }
    }
    
    cout << fixed;
    cout.precision(8);
    cout << mid;
    
    return 0;
}
