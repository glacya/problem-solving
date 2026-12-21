// BOJ 28449 - 누가 이길까
// 난이도: Gold V
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28449

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
#include <unordered_map>

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<int> a(N);
    vector<int> b(M);
    
    for (int i = 0; i < N; i++) {
        cin >> a[i];
    }
    
    for (int i = 0; i < M; i++) {
        cin >> b[i];
    }
    
    ll a_win = 0;
    ll b_win = 0;
    ll draw = 0;
    
    sort(b.begin(), b.end());
    
    for (int i = 0; i < N; i++) {
        auto it_low = lower_bound(b.begin(), b.end(), a[i]);
        auto it_high = lower_bound(b.begin(), b.end(), a[i] + 1);
        
        ll ae = (ll) distance(b.begin(), it_low);
        ll be = (ll) distance(it_high, b.end());
        
        a_win += ae;
        b_win += be;
        draw += ((ll) M - ae - be);
    }
    
    cout << a_win << " " << b_win << " " << draw;
    
    return 0;
}
