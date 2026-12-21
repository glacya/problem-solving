// BOJ 19470 - Physics
// 난이도: Unrated
// 푼 날짜: 2023-04-28
// https://www.acmicpc.net/problem/19470

#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    
    int n;
    double c;
    cin >> n >> c;
    
    vector<double> init_velocity(n);
    
    for (int i = 0; i < n; i++) {
        double v, x, y;
        cin >> v >> x >> y;
        
        init_velocity[i] = v;
    }
    
    sort(init_velocity.begin(), init_velocity.end());
    
    int q;
    cin >> q;
    cout << fixed;
    cout.precision(3);
    
    for (int i = 0; i < q; i++) {
        double t;
        int k;
        cin >> t >> k;
        
        double result = sqrt(2.0 * c * t + init_velocity[k - 1] * init_velocity[k - 1]);
        cout << result << "\n";
    }

    return 0;
}
