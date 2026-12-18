// BOJ 16837 - Manhattan
// 난이도: Gold I
// 푼 날짜: 2023-06-08
// https://www.acmicpc.net/problem/16837

#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    double d;
    cin >> d;
    
    double answer = d * sqrt(2.0);
    
    cout << fixed;
    cout.precision(12);

    double manhat = floor(d) + 1.0;
    
    if (manhat >= answer) {
        answer = manhat;
    }
    cout << answer;

    return 0;
}
