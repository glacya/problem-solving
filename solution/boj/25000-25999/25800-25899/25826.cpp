// BOJ 25826 - 2차원 배열 다중 업데이트 단일 합
// 난이도: Gold IV
// 푼 날짜: 2023-09-30
// https://www.acmicpc.net/problem/25826

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Rect {
public:
    int i1;
    int i2;
    int j1;
    int j2;
    ll k;
    
    Rect() {}
    Rect(int i1, int i2, int j1, int j2, ll k) {
        this->i1 = i1;
        this->i2 = i2;
        this->j1 = j1;
        this->j2 = j2;
        this->k = k;
    }
};

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<ll>> arr(n, vector<ll>(n));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> arr[i][j];
        }
    }
    
    vector<Rect> rects(m - 1);
    for (int z = 0; z < m; z++) {
        int q;
        cin >> q;
        
        if (q == 1) {
            int i1, i2, j1, j2;
            ll x;
            cin >> i1 >> j1 >> i2 >> j2 >> x;
            
            rects[z] = Rect(i1, i2, j1, j2, x);
        }
        else {
            int i1, i2, j1, j2;
            cin >> i1 >> j1 >> i2 >> j2;
            
            ll sum = 0;
            for (int i = i1; i <= i2; i++) {
                for (int j = j1; j <= j2; j++) {
                    sum += arr[i][j];
                }
            }
            
            for (int i = 0; i < m - 1; i++) {
                ll xlen = 0;
                ll ylen = 0;
                
                if (!(i1 > rects[i].i2 || i2 < rects[i].i1)) {
                    ll tx = max(i2, rects[i].i2) - min(i1, rects[i].i1) + 1;
                    ll bx = i2 - i1 + 1;
                    ll rx = rects[i].i2 - rects[i].i1 + 1;
                    xlen = (ll) (bx + rx - tx);
                }
                
                if (!(j1 > rects[i].j2 || j2 < rects[i].j1)) {
                    ll ty = max(j2, rects[i].j2) - min(j1, rects[i].j1) + 1;
                    ll by = j2 - j1 + 1;
                    ll ry = rects[i].j2 - rects[i].j1 + 1;
                    ylen = (ll) (by + ry - ty);
                }
                
                sum += (xlen * ylen * rects[i].k);
            }
            cout << sum;
        }
    }
}
