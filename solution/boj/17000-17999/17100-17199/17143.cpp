// BOJ 17143 - 낚시왕
// 난이도: Gold I
// 푼 날짜: 2023-11-10
// https://www.acmicpc.net/problem/17143

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Shark {
public:
    int d;
    int speed;
    int size = 0;
    
    Shark() {}
    Shark(int sp, int d, int sz) {
        this->speed = sp;
        this->d = d;
        this->size = sz;
    }
};

int main() {
    fastio;
    
    int n, m, shark;
    cin >> n >> m >> shark;
    
    vector<vector<Shark>> pond(n, vector<Shark>(m));
    
    for (int i = 0; i < shark; i++) {
        int x, y, s, d, z;
        cin >> x >> y >> s >> d >> z;
        
        if (x == 1 && d == 1) d = 2;
        if (x == n && d == 2) d = 1;
        
        if (y == m && d == 3) d = 4;
        if (y == 1 && d == 4) d = 3;
        
        pond[x - 1][y - 1] = Shark(s, d, z);
    }
    
    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < m; j++) {
    //         cout << pond[i][j].size << " ";
    //     }
    //     cout << "\n";
    // }
    // cout << "\n";
    
    int total_size = 0;
    
    for (int fi = 0; fi < m; fi++) {
        vector<vector<Shark>> new_pond(n, vector<Shark>(m));
        
        for (int j = 0; j < n; j++) {
            if (pond[j][fi].size > 0) {
                total_size += pond[j][fi].size;
                pond[j][fi] = Shark();
                break;
            }
        }
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (pond[i][j].size > 0) {
                    int nx = i;
                    int ny = j;
                    
                    int sz = pond[i][j].size;
                    int speed = pond[i][j].speed;
                    int d = pond[i][j].d;
                    
                    if (d < 3) {
                        if (n > 1) {
                            int init = (2 * n - 2 - i + + speed) % (2 * n - 2);
                            if (d == 2) {
                                init = (i + speed) % (2 * n - 2);
                            }
                            
                            nx = (init < (n - 1) ? init : 2 * n - 2 - init);
                            d = (init < (n - 1) ? 2 : 1);
                        }
                    }
                    else {
                        if (m > 1) {
                            int init = (2 * m - 2 - j + speed) % (2 * m - 2);
                            
                            if (d == 3) {
                                init = (j + speed) % (2 * m - 2);
                            }
                            
                            ny = (init < (m - 1) ? init : 2 * m - 2 - init);
                            d = (init < (m - 1) ? 3 : 4);
                        }
                    }
                    
                    if (new_pond[nx][ny].size < sz) {
                        // cout << "Moving shark with size " << sz << " from (" << i << ", " << j;
                        // cout << ") to (" << nx << ", " << ny << ")\n";
                        new_pond[nx][ny] = Shark(speed, d, sz);
                    }
                }
            }
        }
        
        // for (int i = 0; i < n; i++) {
        //     for (int j = 0; j < m; j++) {
        //         cout << new_pond[i][j].size << " ";
        //     }
        //     cout << "\n";
        // }
        // cout << "\n";
        
        pond = new_pond;
    }
    
    cout << total_size;
}
