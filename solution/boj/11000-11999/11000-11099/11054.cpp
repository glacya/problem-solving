// BOJ 11054 - 가장 긴 바이토닉 부분 수열
// 난이도: Gold IV
// 푼 날짜: 2023-03-13
// https://www.acmicpc.net/problem/11054

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> sequence(N);
    for (int i = 0; i < N; i++) {
        cin >> sequence[i];
    }
    
    int maximum_length = 1;
    vector<int> inc_dp(N, 1);
    vector<int> dec_dp(N, 1);
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < i; j++) {
            if (sequence[j] < sequence[i])
                inc_dp[i] = max(inc_dp[i], inc_dp[j] + 1);
                
            if (sequence[N - j - 1] < sequence[N - i - 1])
                dec_dp[N - i - 1] = max(dec_dp[N - i - 1], dec_dp[N - j - 1] + 1);
        }
    }
    
    for (int i = 0; i < N; i++) {
        maximum_length = max(maximum_length, inc_dp[i] + dec_dp[i] - 1);
    }
    
    cout << maximum_length;

    return 0;
}
