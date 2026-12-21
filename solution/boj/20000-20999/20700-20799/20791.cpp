// BOJ 20791 - Determinant Strikes Back
// 난이도: Platinum IV
// 푼 날짜: 2023-03-29
// https://www.acmicpc.net/problem/20791

#include <iostream>
#include <vector>

using namespace std;
typedef __int128 bint;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    bint M = 1e9 + 7;
    while (1) {
        int n, x0;
        cin >> n >> x0;
        
        if (cin.eof()) break;

        bint x = (bint) x0;
        
        bint powofx = 1;
        int power = n - 1;
        bint frame = x;
        
        while (power > 0) {
            if (power % 2) {
                powofx = (powofx * frame) % M;
            }
            frame = (frame * frame) % M;
            power >>= 1;
        }
        
        vector<bint> a(n);
        
        for (int i = 0; i < n; i++) {
            int ai;
            cin >> ai;
            a[i] = (bint) ai;
        }
        
        bint total = x;
        
        for (int i = 0; i < n; i++) {
            int bi;
            cin >> bi;
            total = (total + (a[i] * (bint) bi) % M) % M;
        }
        
        total = (total * powofx) % M;
        
        cout << (int) total << "\n";
    }
    
    return 0;
}
