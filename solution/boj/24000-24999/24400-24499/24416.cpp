// BOJ 24416 - 알고리즘 수업 - 피보나치 수 1
// 난이도: Bronze I
// 푼 날짜: 2023-05-23
// https://www.acmicpc.net/problem/24416

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    int n;
    cin >> n;
    
    int f1 = 1;
    int f2 = 1;
    
    for (int i = 0; i < n - 2; i++) {
        int f3 = f1 + f2;
        f1 = f2;
        f2 = f3;
    }
    
    cout << f2 << " " << n - 2;
   
    return 0;
}
