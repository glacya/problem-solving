// BOJ 27923 - 햄버거최대 몇개드실수있나요?
// 난이도: Gold IV
// 푼 날짜: 2023-07-15
// https://www.acmicpc.net/problem/27923

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, K, L;
    cin >> N >> K >> L;
    
    vector<ll> burgers(N);
    
    for (int i = 0; i < N; i++) {
        cin >> burgers[i];
    }
    
    vector<ll> coke(K);
    
    for (int i = 0; i < K; i++) {
        int t;
        cin >> t;
        
        coke[i] = t - 1;
    }
    
    sort(burgers.begin(), burgers.end(), std::greater<ll>());
    sort(coke.begin(), coke.end());
    ll total = 0;
    
    vector<int> reduction(N);
    
    for (int i = 0; i < N; i++) {
        auto i1 = lower_bound(coke.begin(), coke.end(), (ll) (i - L + 1));
        auto i2 = lower_bound(coke.begin(), coke.end(), (ll) (i + 1));
        
        int d1 = distance(i1, coke.end());
        int d2 = distance(i2, coke.end());

        reduction[i] = d1 - d2;
    }
    
    sort(reduction.begin(), reduction.end(), std::greater<ll>());
    
    for (int i = 0; i < N; i++) {
        total += (burgers[i] >> min(63, reduction[i]));
    }
    
    cout << total;
    
    return 0;
}
