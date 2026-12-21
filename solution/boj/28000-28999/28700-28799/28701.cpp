// BOJ 28701 - 세제곱의 합
// 난이도: Bronze V
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28701

#include <iostream>
#include <vector>

using namespace std;


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N;
    cin >> N;

    int s1 = 0;
    
    for (int i = 1; i <= N; i++) {
        s1 += i;
    }
    
    cout << s1 << "\n" << s1 * s1 << "\n" << s1 * s1;
    
    return 0;
}
