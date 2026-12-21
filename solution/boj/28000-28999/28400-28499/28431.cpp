// BOJ 28431 - 양말 짝 맞추기
// 난이도: Bronze IV
// 푼 날짜: 2023-08-06
// https://www.acmicpc.net/problem/28431

#include <iostream>
#include <vector>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    vector<int> happen(10);
    
    for (int i = 0; i < 5; i++) {
        int x;
        cin >> x;
        happen[x]++;
    }
    
    for (int i = 0; i < 10; i++) {
        if (happen[i] % 2 == 1) {
            cout << i;
            break;
        }
    }

    return 0;
}
