// BOJ 28438 - 행렬 연산 (행렬 계산하기)
// 난이도: Silver III
// 푼 날짜: 2023-08-06
// https://www.acmicpc.net/problem/28438

#include <iostream>
#include <vector>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, M, Q;
    cin >> N >> M >> Q;
    
    vector<int> rows(N);
    vector<int> columns(M);
    
    while (Q--) {
        int q;
        cin >> q;
        
        if (q == 1) {
            int r, v;
            cin >> r >> v;
            rows[r - 1] += v;
        }
        else {
            int c, v;
            cin >> c >> v;
            columns[c - 1] += v;
        }
    }
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << rows[i] + columns[j] << " ";
        }
        cout << "\n";
    }

    return 0;
}
