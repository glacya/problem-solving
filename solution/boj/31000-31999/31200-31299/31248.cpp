// BOJ 31248 - 3+1 하노이 탑
// 난이도: Gold III
// 푼 날짜: 2024-01-15
// https://www.acmicpc.net/problem/31248

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

char pc(int x) {
    return (char) x + 'A';
}

void hanoi(int n, int from, int to) {
    int an = 3 - from - to;
    
    if (n == 1) {
        cout << pc(from) << " " << pc(to) << "\n";
        return;
    }
    
    hanoi(n - 1, from, an);
    cout << pc(from) << " " << pc(to) << "\n";
    hanoi(n - 1, an, to);
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    int k = n - 2;
    int ans = 0;
    while (k >= 0) {
        ans += (1 << k) + 2;
        k -= 2;
    }

    if (k == -1) ans++;
    
    cout << ans << "\n";
    
    int from = 0;
    int to = 1;
    int an = 2;
    
    while (1) {
        if (n == 1) {
            cout << pc(from) << " D\n";
            break;
        }
        else if (n == 2) {
            cout << pc(from) << " " << pc(to) << "\n";
            cout << pc(from) << " D\n";
            cout << pc(to) << " D\n";
            break;
        }
        else {
            hanoi(n - 2, from, to);
            cout << pc(from) << " " << pc(an) << "\n";
            cout << pc(from) << " D\n";
            cout << pc(an) << " D\n";
            n -= 2;
            
            int v1, v2, v3;
            v1 = to;
            v2 = an;
            v3 = from;
            
            from = v1;
            to = v2;
            an = v3;
        }
    }
}
