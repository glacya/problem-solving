// BOJ 28447 - 마라탕 재료 고르기
// 난이도: Silver II
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28447

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;
typedef long long ll;

int global = -1e9;
int N, K;
vector<vector<int>> synergy;

void backtrack(vector<bool> &travel, int start, int amount) {
    if (amount == K) {
        int taste = 0;
        for (int i = 0; i < N; i++) {
            for (int j = i + 1; j < N; j++) {
                if (travel[i] && travel[j]) {
                    taste += synergy[i][j];
                }
            }
        }
        global = max(taste, global);
        
        return;
    }
    
    for (int i = start; i < N; i++) {
        travel[i] = true;
        backtrack(travel, i + 1, amount + 1);
        travel[i] = false;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    cin >> N >> K;
    
    synergy = vector<vector<int>>(N, vector<int>(N));
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> synergy[i][j];
        }
    }
    
    vector<bool> travel(N);
    backtrack(travel, 0, 0);
    
    cout << global;
    
    return 0;
}
