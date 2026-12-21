// BOJ 21758 - 꿀 따기
// 난이도: Gold V
// 푼 날짜: 2026-12-07
// https://www.acmicpc.net/problem/21758

#include <iostream>
#include <iomanip>
#include <vector>
#include <array>
#include <queue>
#include <algorithm>
#include <map>
#include <cstring>
#include <tuple>
#include <cmath>
#include <type_traits>

using namespace std;
using ll = long long;
using ld = long double;

ld pi = 3.14159253;

int main() {    
    
    int n;
    cin >> n;

    vector<ll> honey(n);
    vector<ll> prefix_sum(n);
    vector<ll> postfix_sum(n);

    for (int i = 0; i < n; i++) 
        cin >> honey[i];

    ll pre_sum = 0;
    ll post_sum = 0;

    for (int i = 0; i < n; i++) {
        prefix_sum[i] = honey[i] + pre_sum;
        pre_sum = prefix_sum[i];
    }

    for (int i = n - 1; i >= 0; i--) {
        postfix_sum[i] = honey[i] + post_sum;
        post_sum = postfix_sum[i];
    }

    ll ans = 0;

    for (int i = 1; i < n; i++) {
        ans = max(ans, prefix_sum[n - 1] * 2 - prefix_sum[i] - honey[0] - honey[i]);
    }

    for (int i = n - 2; i >= 0; i--) {
        ans = max(ans, postfix_sum[0] * 2 - postfix_sum[i] - honey[n - 1] - honey[i]);
    }

    for (int i = 1; i < n - 1; i++) {
        ans = max(ans, prefix_sum[i] - honey[0] + postfix_sum[i] - honey[n - 1]);
    }

    cout << ans;


    return 0;
}
