// BOJ 4782 - 분수 뺄셈
// 난이도: Gold II
// 푼 날짜: 2023-07-06
// https://www.acmicpc.net/problem/4782

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;
typedef pair<ll, ll> pl;

bool comp(pl &p1, pl &p2) {
    if (p1.first * p2.second == p1.second * p2.first) {
        return p1.first < p2.first;
    }
    return p1.first * p2.second < p1.second * p2.first;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    while (1) {
        ll b, n;
        cin >> b >> n;
        
        if (b == 0 && n == 0) break;
        
        vector<pl> fr;
        
        for (ll m = 0; m < n; m++) {
            ll rhs = b * m * (2 * n - m);
            ll lhs = n * n;
            
            if (rhs % lhs == 0) {
                if (m > 0)
                    fr.push_back(make_pair(rhs / lhs, m));
                fr.push_back(make_pair(rhs / lhs, 2 * n - m));
            }
        }
        
        sort(fr.begin(), fr.end(), comp);
        
        for (pl p: fr) {
            cout << p.first << "/" << p.second << " ";
        }
        cout << "\n";
    }

    return 0;
}
