// BOJ 4344 - 평균은 넘겠지
// 난이도: Bronze I
// 푼 날짜: 2023-06-21
// https://www.acmicpc.net/problem/4344

#include <iostream>
#include <vector>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin >> t;
    
    for (int z = 0; z < t; z++) {
        int n;
        cin >> n;
        
        vector<int> score(n);
        
        int total = 0;
        for (int i = 0; i < n; i++) {
            cin >> score[i];
            total += score[i];
        }
        
        int over_avg = 0;
        for (int i = 0; i < n; i++) {
            if (n * score[i] > total) over_avg++;
        }
        
        cout << fixed;
        cout.precision(3);
        cout << ((double) (over_avg * 100) / (double) n) + 1e-6 << "%\n";
    }

    return 0;
}
