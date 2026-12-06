// BOJ 2565 - 전깃줄
// 난이도: Gold V
// 푼 날짜: 2023-03-25
// https://www.acmicpc.net/problem/2565

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool comp(pair<int, int> a, pair<int, int> b) {
    return a.first < b.first;
}

int main() {
    int N;
    cin >> N;
    
    vector<pair<int, int>> wires(N);
    
    for (int i = 0; i < N; i++) {
        int A, B;
        cin >> A >> B;
        
        wires[i] = make_pair(A, B);
    }
    
    sort(wires.begin(), wires.end(), comp);
    
    vector<int> dp(N, 1);
    int max_length = 0;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < i; j++) {
            if (wires[i].second > wires[j].second) {
                dp[i] = max(dp[i], dp[j] + 1);
            }
        }
        max_length = max(max_length, dp[i]);
    }
    
    cout << N - max_length;

    return 0;
}
