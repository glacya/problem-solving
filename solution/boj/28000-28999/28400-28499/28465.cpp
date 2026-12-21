// BOJ 28465 - 피보나치 사각형
// 난이도: Gold V
// 푼 날짜: 2023-08-23
// https://www.acmicpc.net/problem/28465

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int fib_square(int a, int b, int x, int y, int rect_level) {
    if (a == b) return 1;
    
    if (a > b) {
        if (x < a - b) {
            return fib_square(a - b, b, x, y, rect_level - 1);
        }
        else if (x >= b) {
            return fib_square(a - b, b, x - b, y, rect_level - 1);
        }
        else return rect_level;
    }
    else {
        if (y < b - a) {
            return fib_square(a, b - a, x, y, rect_level - 1);
        }
        else if (y >= a) {
            return fib_square(a, b - a, x, y - a, rect_level - 1);
        }
        else return rect_level;
    }
}

int main()
{
    int a, b, x, y;
    cin >> a >> b >> x >> y;
    
    vector<int> fib(44);
    fib[0] = 1;
    fib[1] = 1;
    
    int max_side = max(a, b);
    
    if (max_side == 1) {
        cout << 1;
        return 0;
    }
    
    int rect_level = 45;
    for (int i = 2; i < 44; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
        if (fib[i] == max_side) {
            rect_level = i;
            break;
        }
    }
    
    cout << fib_square(a, b, x, y, rect_level);

    return 0;
}
