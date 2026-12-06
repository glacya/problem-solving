// BOJ 2631 - 줄세우기
// 난이도: Gold IV
// 푼 날짜: 2023-07-15
// https://www.acmicpc.net/problem/2631

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N;
    cin >> N;
    
    vector<int> children(N);
    vector<int> dp(N, 1);
    
    for (int i = 0; i < N; i++) {
        cin >> children[i];
    }
    
    int maximum = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < i; j++) {
            if (children[j] < children[i]) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        maximum = max(maximum, dp[i]);
    }
    
    cout << N - maximum;
    
    return 0;
}
