// BOJ 3964 - 팩토리얼과 거듭제곱
// 난이도: Gold II
// 푼 날짜: 2023-06-12
// https://www.acmicpc.net/problem/3964

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    ll t;
    cin >> t;
    
    for (ll z = 0; z < t; z++) {
        ll n, k;
        cin >> n >> k;
        
        ll ks = k;
        ll min_power = 1e18;
        for (ll i = 2; i * i <= k; i++) {
            ll count = 0;
            while (ks % i == 0) {
                count++;
                ks /= i;
            }
            if (count > 0) {
                ll pc = 0;
                ll ns = n;
                while (ns) {
                    ns /= i;
                    pc += ns;
                }
                min_power = min(min_power, pc / count);
            }
        }
        if (ks != 1) {
            ll pc = 0;
            ll ns = n;
            while (ns) {
                ns /= ks;
                pc += ns;
            }
            min_power = min(min_power, pc);
        }
        
        cout << min_power << "\n";
    }

    return 0;
}
