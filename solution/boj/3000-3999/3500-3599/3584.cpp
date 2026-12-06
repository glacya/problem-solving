// BOJ 3584 - 가장 가까운 공통 조상
// 난이도: Gold IV
// 푼 날짜: 2023-07-08
// https://www.acmicpc.net/problem/3584

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin >> t; 
    
    while (t--) {
        int N;
        cin >> N;
        
        vector<int> tree(N + 1);
        
        for (int i = 1; i < N; i++) {
            int a, b;
            cin >> a >> b;

            tree[b] = a;
        }
        
        int x, y;
        cin >> x >> y;
        
        int xd = 0;
        int xt = x;
        int yd = 0;
        int yt = y;
        
        while (tree[xt] > 0) {
            xd++;
            xt = tree[xt];
        }
        while (tree[yt] > 0) {
            yd++;
            yt = tree[yt];
        }
        
        while (xd < yd) {
            y = tree[y];
            yd--;
        }
        while (xd > yd) {
            x = tree[x];
            xd--;
        }
        
        while (1) {
            if (x == y) {
                cout << x << "\n";
                break;
            }
            x = tree[x];
            y = tree[y];
        }
    }
    
    return 0;
}
