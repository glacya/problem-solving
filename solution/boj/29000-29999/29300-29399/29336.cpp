// BOJ 29336 - 월향, 비상
// 난이도: Silver II
// 푼 날짜: 2023-08-27
// https://www.acmicpc.net/problem/29336

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    vector<ll> potential(n);
    vector<ll> timestamp(m);
    vector<ll> milestone(m);
    
    for (int i = 0; i < n; i++) {
        cin >> potential[i];
    }
    
    for (int i = 0; i < m; i++) {
        cin >> timestamp[i] >> milestone[i];
    }
    
    sort(potential.begin(), potential.end(), std::greater<ll>());
    
    ll work_total = 0;
    int index = 0;
    
    for (int i = 0; i < m; i++) {
        if (i == m - 1) {
            while (index < n) {
                work_total += timestamp[i] + potential[index];
                index++;
            }
        }
        else {
            while (index < n && work_total < milestone[i]) {
                work_total += timestamp[i] + potential[index];
                index++;
            }
        }
        
        if (work_total < milestone[i]) {
            cout << -1;
            return 0;
        }
    }
    
    cout << work_total << "\n";
    
    return 0;
}
