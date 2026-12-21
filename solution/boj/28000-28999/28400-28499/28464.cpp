// BOJ 28464 - Potato
// 난이도: Silver V
// 푼 날짜: 2023-08-23
// https://www.acmicpc.net/problem/28464

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main()
{
    int N;
    cin >> N;
    
    vector<int> potato(N);
    
    for (int i = 0; i < N; i++) {
        cin >> potato[i];    
    }
    
    sort(potato.begin(), potato.end());
    
    int p1 = 0;
    int p2 = 0;
    for (int i = 0; i < N; i++) {
        if (i < N / 2) {
            p1 += potato[i];
        }
        else {
            p2 += potato[i];
        }
    }
    cout << p1 << " " << p2;

    return 0;
}
