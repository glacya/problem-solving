// BOJ 14938 - 서강그라운드
// 난이도: Gold IV
// 푼 날짜: 2023-02-27
// https://www.acmicpc.net/problem/14938

#include <vector>
#include <iostream>
#include <algorithm>
#include <unordered_set>
#include <string>

using namespace std;

void floyd_warshall(int N, vector<vector<int>> &dist) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                dist[j][k] = min(dist[j][k], dist[j][i] + dist[i][k]);
            }
        }
    }
}

int main(void) {
    int N, M, R;
    cin >> N >> M >> R;
    
    vector<int> item_count(N);
    vector<vector<int>> dist;
    
    for (int i = 0; i < N; i++) {
        cin >> item_count[i];
        vector<int> dist_row(N, 0x3fffffff);
        dist_row[i] = 0;
        dist.push_back(dist_row);
    }
    
    for (int i = 0; i < R; i++) {
        int A, B, L;
        cin >> A >> B >> L;
        
        dist[A - 1][B - 1] = L;
        dist[B - 1][A - 1] = L;
    }
    
    floyd_warshall(N, dist);
    
    int maximum = 0;
    for (int i = 0; i < N; i++) {
        int item_sum = 0;
        for (int j = 0; j < N; j++) {
            if (dist[i][j] <= M) {
                item_sum += item_count[j];
            }
        }
        maximum = max(item_sum, maximum);
    }
    
    cout << maximum;
    
    return 0;
}
