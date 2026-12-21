// BOJ 21277 - 짠돌이 호석
// 난이도: Gold III
// 푼 날짜: 2023-09-24
// https://www.acmicpc.net/problem/21277

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n1, m1;
    cin >> n1 >> m1;
    
    vector<vector<bool>> p1(n1, vector<bool>(m1));
    
    for (int i = 0; i < n1; i++) {
        string s;
        cin >> s;
        
        for (int j = 0; j < m1; j++) {
            p1[i][j] = (s[j] == '1');
        }
    }
    
    int n2, m2;
    cin >> n2 >> m2;
    
    vector<vector<vector<bool>>> p2rotate(4);
    vector<vector<bool>> p0(n2, vector<bool>(m2));
    for (int i = 0; i < n2; i++) {
        string s;
        cin >> s;
        
        for (int j = 0; j < m2; j++) {
            p0[i][j] = (s[j] == '1');
        }
    }
    p2rotate[0] = p0;
    
    vector<vector<bool>> p90(m2, vector<bool>(n2));
    for (int i = 0; i < m2; i++) {
        for (int j = 0; j < n2; j++) {
            p90[i][j] = p0[j][m2 - i - 1];
        }
    }
    
    vector<vector<bool>> p180(n2, vector<bool>(m2));
    for (int i = 0; i < n2; i++) {
        for (int j = 0; j < m2; j++) {
            p180[i][j] = p0[n2 - i - 1][m2 - j - 1];
        }
    }
    
    vector<vector<bool>> p270(m2, vector<bool>(n2));
    for (int i = 0; i < m2; i++) {
        for (int j = 0; j < n2; j++) {
            p270[i][j] = p0[n2 - j - 1][i];
        }
    }
    
    p2rotate[1] = p90;
    p2rotate[2] = p180;
    p2rotate[3] = p270;
    
    int min_area = 0x7fffffff;
    for (int t = 0; t < 4; t++) {
        int xs = p2rotate[t].size();
        int ys = p2rotate[t][0].size();
        for (int x = 1 - xs; x <= n1; x++) {
            for (int y = 1 - ys; y <= m1; y++) {
                int xl = max(n1, x + xs) - min(0, x);
                int yl = max(m1, y + ys) - min(0, y);
                
                if (xl * yl >= min_area) continue;
                
                bool succ = true;
                for (int i = max(0, x); i < min(n1, x + xs) && succ; i++) {
                    for (int j = max(0, y); j < min(m1, y + ys) && succ; j++) {
                        if (p1[i][j] && p2rotate[t][i - x][j - y]) {
                            succ = false;
                        }
                    }
                }
                
                if (succ) {
                    min_area = xl * yl;
                }
            }
        }
    }
    
    cout << min_area;
    
    return 0;
}
